package Controllers;

import Models.Purchases;
import Models.PurchasesDao;
import Models.Sales;
import Models.SalesDao;
import Models.Session;
import Utils.Dialogs;
import Utils.Money;
import Utils.TableUtil;
import Views.ReceiptDialog;
import Views.SystemView;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import javax.swing.JTable;
import javax.swing.table.DefaultTableModel;

/**
 * Pestaña Reportes: compras y ventas realizadas (solo Administrador).
 */
public class ReportsController extends MouseAdapter {

    private static final int TAB_INDEX = 7;

    private final SystemView views;
    private final SalesDao salesDao = new SalesDao();
    private final PurchasesDao purchasesDao = new PurchasesDao();

    public ReportsController(SystemView views) {
        this.views = views;
        this.views.jLabelReports.addMouseListener(this);
        // Doble clic en un reporte: reimprimir ticket o comprobante
        this.views.table_all_sales.addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                if (e.getClickCount() == 2) {
                    Integer id = selectedId(views.table_all_sales);
                    if (id != null) {
                        ReceiptDialog.show(views, salesDao.getReceipt(id));
                    }
                }
            }
        });
        this.views.table_all_purchases.addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                if (e.getClickCount() == 2) {
                    Integer id = selectedId(views.table_all_purchases);
                    if (id != null) {
                        ReceiptDialog.show(views, purchasesDao.getReceipt(id));
                    }
                }
            }
        });
        this.views.table_all_sales.setToolTipText("Doble clic para ver y reimprimir el ticket");
        this.views.table_all_purchases.setToolTipText("Doble clic para ver y reimprimir el comprobante");
    }

    private static Integer selectedId(JTable table) {
        int row = table.getSelectedRow();
        if (row < 0) {
            return null;
        }
        return Integer.valueOf(table.getValueAt(row, 0).toString());
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() != views.jLabelReports) {
            return;
        }
        if (!Session.isAdmin()) {
            views.jTabbedPane1.setEnabledAt(TAB_INDEX, false);
            views.jLabelReports.setEnabled(false);
            Dialogs.warning("Solo un Administrador puede ver los reportes.");
            return;
        }
        views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
        loadReports();
    }

    public void loadReports() {
        DefaultTableModel purchases = TableUtil.clear(views.table_all_purchases);
        for (Purchases p : purchasesDao.listAllPurchasesQuery()) {
            purchases.addRow(new Object[]{p.getId(), p.getSupplier_name_product(), Money.format(p.getTotal()), p.getCreated()});
        }
        DefaultTableModel sales = TableUtil.clear(views.table_all_sales);
        for (Sales s : salesDao.listAllSalesQuery()) {
            sales.addRow(new Object[]{s.getId(), s.getCustomer_name(), s.getEmployee_name(),
                Money.format(s.getTotal_to_pay()), s.getSale_date()});
        }
    }
}
