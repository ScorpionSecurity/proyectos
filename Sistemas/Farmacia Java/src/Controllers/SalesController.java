package Controllers;

import Models.BusinessException;
import Models.Customers;
import Models.CustomersDao;
import Models.LineItem;
import Models.Payment;
import Models.Products;
import Models.ProductsDao;
import Models.Sales;
import Models.SalesDao;
import Models.Session;
import Utils.Dialogs;
import Utils.Money;
import Utils.TableUtil;
import Utils.Validator;
import Views.PaymentDialog;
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

public class SalesController implements ActionListener {

    private static final int TAB_INDEX = 2;

    // Columnas de la tabla de venta
    private static final int COL_ID = 0, COL_NAME = 1, COL_QTY = 2, COL_PRICE = 3, COL_SUBTOTAL = 4, COL_CUSTOMER = 5;

    private final SalesDao saleDao;
    private final SystemView views;
    private final ProductsDao productDao = new ProductsDao();
    private final CustomersDao customersDao = new CustomersDao();

    public SalesController(Sales sale, SalesDao saleDao, SystemView views) {
        this.saleDao = saleDao;
        this.views = views;

        this.views.btn_add_product_sale.addActionListener(this);
        this.views.btn_confirm_sale.addActionListener(this);
        this.views.btn_remove_sale.addActionListener(this);
        this.views.btn_new_sale.addActionListener(this);

        this.views.txt_sale_product_code.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                if (e.getKeyCode() == KeyEvent.VK_ENTER) {
                    searchProduct();
                }
            }
        });
        this.views.txt_sale_customer_id.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                if (e.getKeyCode() == KeyEvent.VK_ENTER) {
                    searchCustomer();
                }
            }
        });
        this.views.txt_sale_quantity.addKeyListener(new KeyAdapter() {
            @Override
            public void keyReleased(KeyEvent e) {
                if (e.getKeyCode() == KeyEvent.VK_ENTER) {
                    addProduct();
                } else {
                    updateSubtotal();
                }
            }
        });
        this.views.jLabelSales.addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
                views.txt_sale_product_code.requestFocus();
            }
        });
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (e.getSource() == views.btn_add_product_sale) {
            addProduct();
        } else if (e.getSource() == views.btn_remove_sale) {
            removeSelected();
        } else if (e.getSource() == views.btn_confirm_sale) {
            insertSale();
        } else if (e.getSource() == views.btn_new_sale) {
            if (views.sales_table.getRowCount() == 0 || Dialogs.confirm("¿Descartar la venta en curso?")) {
                cleanAllFieldsSales();
                cleanTableTemp();
            }
        }
    }

    private void searchProduct() {
        String text = Validator.text(views.txt_sale_product_code);
        if (text.isEmpty()) {
            Dialogs.warning("Escriba el codigo del producto a vender.");
            return;
        }
        Integer code = Validator.positiveInt(text);
        Products product = code == null ? new Products() : productDao.searchCode(code);
        if (product.getName() == null) {
            Dialogs.warning("No existe ningun producto con ese codigo.");
            cleanFieldsSales();
            views.txt_sale_product_code.requestFocus();
            return;
        }
        views.txt_sale_product_name.setText(product.getName());
        views.txt_sale_product_id.setText(String.valueOf(product.getId()));
        views.txt_sale_stok.setText(String.valueOf(product.getProduct_quantity()));
        views.txt_sale_price.setText(Money.format(product.getUnit_price()));
        views.txt_sale_quantity.setText("");
        views.txt_sale_subtotal.setText("");
        if (product.getProduct_quantity() <= 0) {
            Dialogs.warning("El producto \"" + product.getName() + "\" no tiene existencias.");
        }
        views.txt_sale_quantity.requestFocus();
    }

    private void searchCustomer() {
        Integer id = Validator.positiveInt(views.txt_sale_customer_id.getText());
        Customers customer = id == null ? new Customers() : customersDao.searchCustomer(id);
        if (customer.getFull_name() == null) {
            views.txt_sale_customer_name.setText("");
            Dialogs.warning("El cliente no existe. Registrelo primero en el modulo Clientes.");
            views.txt_sale_customer_id.requestFocus();
            return;
        }
        views.txt_sale_customer_name.setText(customer.getFull_name());
        // Actualiza el nombre del cliente en los renglones ya agregados
        DefaultTableModel model = (DefaultTableModel) views.sales_table.getModel();
        for (int i = 0; i < model.getRowCount(); i++) {
            model.setValueAt(customer.getFull_name(), i, COL_CUSTOMER);
        }
        views.txt_sale_product_code.requestFocus();
    }

    private void updateSubtotal() {
        Integer qty = Validator.positiveInt(views.txt_sale_quantity.getText());
        if (qty == null || Validator.isBlank(views.txt_sale_price.getText())) {
            views.txt_sale_subtotal.setText("");
            return;
        }
        BigDecimal price = Money.of(views.txt_sale_price.getText());
        views.txt_sale_subtotal.setText(Money.format(Money.subtotal(price, qty)));
    }

    private void addProduct() {
        if (Validator.isBlank(views.txt_sale_product_id.getText())) {
            Dialogs.warning("Busque un producto por su codigo y presione Enter.");
            views.txt_sale_product_code.requestFocus();
            return;
        }
        Integer qty = Validator.positiveInt(views.txt_sale_quantity.getText());
        if (qty == null) {
            Dialogs.warning("Escriba una cantidad valida (numero entero mayor que 0).");
            views.txt_sale_quantity.requestFocus();
            return;
        }
        int productId = Integer.parseInt(views.txt_sale_product_id.getText().trim());
        int stock = Integer.parseInt(views.txt_sale_stok.getText().trim());
        if (qty > stock) {
            Dialogs.warning("Stock no disponible. Existencia actual: " + stock + ".");
            views.txt_sale_quantity.requestFocus();
            return;
        }
        DefaultTableModel model = (DefaultTableModel) views.sales_table.getModel();
        for (int i = 0; i < model.getRowCount(); i++) {
            if (String.valueOf(model.getValueAt(i, COL_ID)).equals(String.valueOf(productId))) {
                Dialogs.warning("El producto ya esta en la venta. Eliminelo de la tabla si desea cambiar la cantidad.");
                return;
            }
        }
        BigDecimal price = Money.of(views.txt_sale_price.getText());
        model.addRow(new Object[]{productId, views.txt_sale_product_name.getText(), qty,
            Money.format(price), Money.format(Money.subtotal(price, qty)), views.txt_sale_customer_name.getText()});
        calculateSales();
        cleanFieldsSales();
        views.txt_sale_product_code.requestFocus();
    }

    private void removeSelected() {
        int row = views.sales_table.getSelectedRow();
        if (row == -1) {
            Dialogs.warning("Seleccione en la tabla el producto que desea quitar.");
            return;
        }
        ((DefaultTableModel) views.sales_table.getModel()).removeRow(row);
        calculateSales();
        views.txt_sale_product_code.requestFocus();
    }

    private void insertSale() {
        DefaultTableModel model = (DefaultTableModel) views.sales_table.getModel();
        if (model.getRowCount() == 0) {
            Dialogs.warning("Agregue al menos un producto a la venta.");
            return;
        }
        Integer customerId = Validator.positiveInt(views.txt_sale_customer_id.getText());
        if (customerId == null || Validator.isBlank(views.txt_sale_customer_name.getText())) {
            Dialogs.warning("Escriba la identificacion del cliente y presione Enter para validarlo.");
            views.txt_sale_customer_id.requestFocus();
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
        Payment payment = PaymentDialog.ask(views, views.txt_sale_customer_name.getText(), total);
        if (payment == null) {
            return;
        }
        try {
            int saleId = saleDao.registerSale(customerId, Session.getId(), items, payment);
            cleanTableTemp();
            cleanAllFieldsSales();
            ReceiptDialog.show(views, saleDao.getReceipt(saleId));
            views.txt_sale_customer_id.requestFocus();
        } catch (BusinessException ex) {
            Dialogs.warning(ex.getMessage());
        } catch (SQLException ex) {
            Dialogs.dbError("registrar la venta", ex);
        }
    }

    private void calculateSales() {
        BigDecimal total = BigDecimal.ZERO;
        DefaultTableModel model = (DefaultTableModel) views.sales_table.getModel();
        for (int i = 0; i < model.getRowCount(); i++) {
            total = total.add(Money.of(model.getValueAt(i, COL_SUBTOTAL)));
        }
        views.txt_sale_total_to_pay.setText(Money.format(total));
    }

    public void cleanTableTemp() {
        TableUtil.clear(views.sales_table);
        views.txt_sale_total_to_pay.setText("");
    }

    public void cleanFieldsSales() {
        views.txt_sale_product_code.setText("");
        views.txt_sale_product_name.setText("");
        views.txt_sale_quantity.setText("");
        views.txt_sale_product_id.setText("");
        views.txt_sale_price.setText("");
        views.txt_sale_subtotal.setText("");
        views.txt_sale_stok.setText("");
    }

    public void cleanAllFieldsSales() {
        cleanFieldsSales();
        views.txt_sale_customer_id.setText("");
        views.txt_sale_customer_name.setText("");
        views.txt_sale_total_to_pay.setText("");
    }
}
