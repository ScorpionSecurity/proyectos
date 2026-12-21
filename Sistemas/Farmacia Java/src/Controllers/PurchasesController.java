package Controllers;

import Models.BusinessException;
import Models.DynamicComboBox;
import Models.LineItem;
import Models.Products;
import Models.ProductsDao;
import Models.Purchases;
import Models.PurchasesDao;
import Models.Session;
import Utils.Dialogs;
import Utils.Money;
import Utils.TableUtil;
import Utils.Validator;
import Views.ReceiptDialog;
import Views.SystemView;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.math.BigDecimal;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;
import javax.swing.table.DefaultTableModel;

public class PurchasesController implements ActionListener {

    private static final int TAB_INDEX = 1;

    // Columnas de la tabla de compra
    private static final int COL_ID = 0, COL_NAME = 1, COL_QTY = 2, COL_PRICE = 3, COL_SUBTOTAL = 4, COL_SUPPLIER = 5;

    private final PurchasesDao purchaseDao;
    private final SystemView views;
    private final ProductsDao productsDao = new ProductsDao();

    /** Proveedor fijado para la compra en curso (0 = ninguno). */
    private int currentSupplierId = 0;

    public PurchasesController(Purchases purchase, PurchasesDao purchaseDao, SystemView views) {
        this.purchaseDao = purchaseDao;
        this.views = views;

        this.views.btn_add_product_to_buy.addActionListener(this);
        this.views.btn_confirm_purchase.addActionListener(this);
        this.views.btn_remove_purchase.addActionListener(this);
        this.views.btn_new_purchase.addActionListener(this);

        this.views.txt_purchase_product_code.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                if (e.getKeyCode() == KeyEvent.VK_ENTER) {
                    searchProduct();
                }
            }
        });
        KeyAdapter subtotalListener = new KeyAdapter() {
            @Override
            public void keyReleased(KeyEvent e) {
                if (e.getKeyCode() == KeyEvent.VK_ENTER && e.getSource() == views.txt_purchase_price) {
                    addProduct();
                } else {
                    updateSubtotal();
                }
            }
        };
        this.views.txt_purchase_amount.addKeyListener(subtotalListener);
        this.views.txt_purchase_price.addKeyListener(subtotalListener);

        this.views.jLabelPurchases.addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                if (Session.isAdmin()) {
                    views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
                } else {
                    views.jTabbedPane1.setEnabledAt(TAB_INDEX, false);
                    views.jLabelPurchases.setEnabled(false);
                    Dialogs.warning("Solo un Administrador puede registrar compras.");
                }
            }
        });
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (!Session.isAdmin()) {
            return;
        }
        if (e.getSource() == views.btn_add_product_to_buy) {
            addProduct();
        } else if (e.getSource() == views.btn_confirm_purchase) {
            insertPurchase();
        } else if (e.getSource() == views.btn_remove_purchase) {
            removeSelected();
        } else if (e.getSource() == views.btn_new_purchase) {
            if (views.purchases_table.getRowCount() == 0 || Dialogs.confirm("¿Descartar la compra en curso?")) {
                resetPurchase();
            }
        }
    }

    private void searchProduct() {
        String text = Validator.text(views.txt_purchase_product_code);
        if (text.isEmpty()) {
            Dialogs.warning("Escriba el codigo del producto.");
            return;
        }
        Integer code = Validator.positiveInt(text);
        Products product = code == null ? new Products() : productsDao.searchCode(code);
        if (product.getName() == null) {
            Dialogs.warning("No existe ningun producto con ese codigo. Registrelo primero en el modulo Productos.");
            cleanFieldsPurchases();
            views.txt_purchase_product_code.requestFocus();
            return;
        }
        views.txt_purchase_product_name.setText(product.getName());
        views.txt_purchase_id.setText(String.valueOf(product.getId()));
        views.txt_purchase_amount.requestFocus();
    }

    private void updateSubtotal() {
        Integer qty = Validator.positiveInt(views.txt_purchase_amount.getText());
        BigDecimal price = Validator.positiveMoney(views.txt_purchase_price.getText());
        if (qty == null || price == null) {
            views.txt_purchase_subtotal.setText("");
        } else {
            views.txt_purchase_subtotal.setText(Money.format(Money.subtotal(price, qty)));
        }
    }

    private void addProduct() {
        Object selected = views.cmb_purchase_supplier.getSelectedItem();
        if (!(selected instanceof DynamicComboBox)) {
            Dialogs.warning("Seleccione un proveedor. Si la lista esta vacia, registrelo en el modulo Proveedores.");
            return;
        }
        DynamicComboBox supplier = (DynamicComboBox) selected;
        if (currentSupplierId != 0 && currentSupplierId != supplier.getId()) {
            Dialogs.warning("Una compra solo puede tener un proveedor. Termine o descarte la compra actual.");
            return;
        }
        if (Validator.isBlank(views.txt_purchase_id.getText())) {
            Dialogs.warning("Busque un producto por su codigo y presione Enter.");
            views.txt_purchase_product_code.requestFocus();
            return;
        }
        Integer qty = Validator.positiveInt(views.txt_purchase_amount.getText());
        if (qty == null) {
            Dialogs.warning("Escriba una cantidad valida (numero entero mayor que 0).");
            views.txt_purchase_amount.requestFocus();
            return;
        }
        BigDecimal price = Validator.positiveMoney(views.txt_purchase_price.getText());
        if (price == null) {
            Dialogs.warning("El precio de compra debe ser mayor que 0 y tener como maximo 2 decimales.");
            views.txt_purchase_price.requestFocus();
            return;
        }
        int productId = Integer.parseInt(views.txt_purchase_id.getText().trim());
        DefaultTableModel model = (DefaultTableModel) views.purchases_table.getModel();
        for (int i = 0; i < model.getRowCount(); i++) {
            if (String.valueOf(model.getValueAt(i, COL_ID)).equals(String.valueOf(productId))) {
                Dialogs.warning("El producto ya esta en la compra. Eliminelo de la tabla si desea cambiarlo.");
                return;
            }
        }
        model.addRow(new Object[]{productId, views.txt_purchase_product_name.getText(), qty,
            Money.format(price), Money.format(Money.subtotal(price, qty)), supplier.getName()});
        currentSupplierId = supplier.getId();
        views.cmb_purchase_supplier.setEnabled(false);
        cleanFieldsPurchases();
        calculatePurchase();
        views.txt_purchase_product_code.requestFocus();
    }

    private void removeSelected() {
        int row = views.purchases_table.getSelectedRow();
        if (row == -1) {
            Dialogs.warning("Seleccione en la tabla el producto que desea quitar.");
            return;
        }
        ((DefaultTableModel) views.purchases_table.getModel()).removeRow(row);
        calculatePurchase();
        if (views.purchases_table.getRowCount() == 0) {
            currentSupplierId = 0;
            views.cmb_purchase_supplier.setEnabled(true);
        }
        views.txt_purchase_product_code.requestFocus();
    }

    public void calculatePurchase() {
        BigDecimal total = BigDecimal.ZERO;
        DefaultTableModel model = (DefaultTableModel) views.purchases_table.getModel();
        for (int i = 0; i < model.getRowCount(); i++) {
            total = total.add(Money.of(model.getValueAt(i, COL_SUBTOTAL)));
        }
        views.txt_purchase_total_to_pay.setText(model.getRowCount() == 0 ? "" : Money.format(total));
    }

    private void insertPurchase() {
        DefaultTableModel model = (DefaultTableModel) views.purchases_table.getModel();
        if (model.getRowCount() == 0 || currentSupplierId == 0) {
            Dialogs.warning("Agregue al menos un producto a la compra.");
            return;
        }
        List<LineItem> items = new ArrayList<>();
        BigDecimal total = BigDecimal.ZERO;
        for (int i = 0; i < model.getRowCount(); i++) {
            LineItem item = new LineItem(
                    Integer.parseInt(model.getValueAt(i, COL_ID).toString()),
                    String.valueOf(model.getValueAt(i, COL_NAME)),
                    Integer.parseInt(model.getValueAt(i, COL_QTY).toString()),
                    Money.of(model.getValueAt(i, COL_PRICE)));
            items.add(item);
            total = total.add(item.getSubtotal());
        }
        String supplierName = String.valueOf(model.getValueAt(0, COL_SUPPLIER));
        if (!Dialogs.confirm("¿Confirmar la compra a " + supplierName + " por $" + Money.format(total) + "?")) {
            return;
        }
        try {
            int purchaseId = purchaseDao.registerPurchase(currentSupplierId, Session.getId(), items);
            resetPurchase();
            ReceiptDialog.show(views, purchaseDao.getReceipt(purchaseId));
        } catch (BusinessException ex) {
            Dialogs.warning(ex.getMessage());
        } catch (SQLException ex) {
            Dialogs.dbError("registrar la compra", ex);
        }
    }

    private void resetPurchase() {
        cleanTableTemp();
        cleanFieldsPurchases();
        views.txt_purchase_total_to_pay.setText("");
        currentSupplierId = 0;
        views.cmb_purchase_supplier.setEnabled(true);
    }

    public void cleanFieldsPurchases() {
        views.txt_purchase_product_name.setText("");
        views.txt_purchase_price.setText("");
        views.txt_purchase_amount.setText("");
        views.txt_purchase_product_code.setText("");
        views.txt_purchase_subtotal.setText("");
        views.txt_purchase_id.setText("");
    }

    public void cleanTableTemp() {
        TableUtil.clear(views.purchases_table);
    }
}
