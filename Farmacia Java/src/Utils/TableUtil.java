package Utils;

import java.awt.Color;
import java.awt.Component;
import java.awt.Font;
import javax.swing.JTable;
import javax.swing.ListSelectionModel;
import javax.swing.SwingConstants;
import javax.swing.table.DefaultTableCellRenderer;
import javax.swing.table.DefaultTableModel;

public final class TableUtil {

    private static final Color STRIPE = new Color(244, 247, 250);
    private static final Color LOW_STOCK = new Color(255, 225, 225);

    private TableUtil() {
    }

    /** Borra todas las filas de la tabla. */
    public static DefaultTableModel clear(JTable table) {
        DefaultTableModel model = (DefaultTableModel) table.getModel();
        model.setRowCount(0);
        return model;
    }

    /**
     * Estilo uniforme: solo lectura, una fila seleccionable, filas alternadas,
     * encabezado en negritas y columnas indicadas alineadas a la derecha.
     */
    public static void style(JTable table, int... rightAlignedColumns) {
        table.setDefaultEditor(Object.class, null);
        table.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);
        table.setRowHeight(24);
        table.setFillsViewportHeight(true);
        table.getTableHeader().setReorderingAllowed(false);
        table.getTableHeader().setFont(table.getTableHeader().getFont().deriveFont(Font.BOLD));
        StripedRenderer left = new StripedRenderer(SwingConstants.LEFT);
        StripedRenderer right = new StripedRenderer(SwingConstants.RIGHT);
        for (int i = 0; i < table.getColumnCount(); i++) {
            boolean alignRight = false;
            for (int c : rightAlignedColumns) {
                alignRight |= c == i;
            }
            table.getColumnModel().getColumn(i).setCellRenderer(alignRight ? right : left);
        }
    }

    /** Marca en rojo claro las filas cuya columna de existencia este en o por debajo del minimo. */
    public static void highlightLowStock(JTable table, int quantityColumn, int minimum, int... rightAligned) {
        for (int i = 0; i < table.getColumnCount(); i++) {
            boolean alignRight = false;
            for (int c : rightAligned) {
                alignRight |= c == i;
            }
            StripedRenderer r = new StripedRenderer(alignRight ? SwingConstants.RIGHT : SwingConstants.LEFT) {
                @Override
                protected Color background(JTable t, int row) {
                    Object q = t.getValueAt(row, quantityColumn);
                    try {
                        if (q != null && Integer.parseInt(q.toString()) <= minimum) {
                            return LOW_STOCK;
                        }
                    } catch (NumberFormatException ignored) {
                        // valor no numerico: color normal
                    }
                    return super.background(t, row);
                }
            };
            table.getColumnModel().getColumn(i).setCellRenderer(r);
        }
    }

    private static class StripedRenderer extends DefaultTableCellRenderer {

        StripedRenderer(int alignment) {
            setHorizontalAlignment(alignment);
        }

        protected Color background(JTable table, int row) {
            return row % 2 == 0 ? Color.WHITE : STRIPE;
        }

        @Override
        public Component getTableCellRendererComponent(JTable table, Object value, boolean isSelected,
                boolean hasFocus, int row, int column) {
            Component c = super.getTableCellRendererComponent(table, value, isSelected, hasFocus, row, column);
            if (!isSelected) {
                c.setBackground(background(table, row));
                c.setForeground(Color.BLACK);
            }
            setBorder(noFocusBorder);
            if (getHorizontalAlignment() == SwingConstants.LEFT) {
                setText(" " + getText());
            } else {
                setText(getText() + " ");
            }
            return c;
        }
    }
}
