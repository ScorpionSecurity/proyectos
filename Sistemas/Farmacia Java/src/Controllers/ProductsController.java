package Controllers;

import Models.DynamicComboBox;
import Models.Products;
import Models.ProductsDao;
import Models.Session;
import Utils.Dialogs;
import Utils.Money;
import Utils.TableUtil;
import Utils.Validator;
import Views.SystemView;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.math.BigDecimal;
import java.util.List;
import javax.swing.table.DefaultTableModel;

public class ProductsController extends MouseAdapter implements ActionListener, KeyListener {

    private static final int TAB_INDEX = 0;

    private Products product;
    private final ProductsDao productsDao;
    private final SystemView views;

    public ProductsController(Products product, ProductsDao productsDao, SystemView views) {
        this.product = product;
        this.productsDao = productsDao;
        this.views = views;
        this.views.btn_register_product.addActionListener(this);
        this.views.products_table.addMouseListener(this);
        this.views.txt_search_product.addKeyListener(this);
        this.views.btn_update_product.addActionListener(this);
        this.views.btn_delete_product.addActionListener(this);
        this.views.btn_cancel_product.addActionListener(this);
        this.views.jLabelProducts.addMouseListener(this);
        applyPermissions();
    }

    /** El Auxiliar solo puede consultar productos. */
    private void applyPermissions() {
        boolean admin = Session.isAdmin();
        views.btn_register_product.setEnabled(admin);
        views.btn_update_product.setEnabled(admin);
        views.btn_delete_product.setEnabled(admin);
        views.btn_cancel_product.setEnabled(admin);
        views.txt_product_code.setEditable(admin);
        views.txt_product_name.setEditable(admin);
        views.txt_product_description.setEditable(admin);
        views.txt_product_unit_price.setEditable(admin);
        views.cmb_product_category.setEnabled(admin);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (!Session.isAdmin()) {
            return;
        }
        if (e.getSource() == views.btn_register_product) {
            if (readForm() && productsDao.registerProductsQuery(product)) {
                cleanFields();
                listAllProducts();
                Dialogs.info("Producto registrado con exito. Su existencia inicial es 0; registre una compra para surtirlo.");
            }
        } else if (e.getSource() == views.btn_update_product) {
            Integer id = Validator.positiveInt(views.txt_product_id.getText());
            if (id == null) {
                Dialogs.warning("Seleccione un producto de la tabla para modificarlo.");
                return;
            }
            if (readForm()) {
                product.setId(id);
                if (productsDao.updateProductQuery(product)) {
                    cleanFields();
                    listAllProducts();
                    Dialogs.info("Producto modificado con exito.");
                }
            }
        } else if (e.getSource() == views.btn_delete_product) {
            int row = views.products_table.getSelectedRow();
            if (row == -1) {
                Dialogs.warning("Seleccione el producto que desea eliminar.");
                return;
            }
            int id = Integer.parseInt(views.products_table.getValueAt(row, 0).toString());
            String name = String.valueOf(views.products_table.getValueAt(row, 2));
            if (Dialogs.confirm("¿Eliminar el producto \"" + name + "\"?") && productsDao.deleteProductQuery(id)) {
                cleanFields();
                listAllProducts();
                Dialogs.info("Producto eliminado con exito.");
            }
        } else if (e.getSource() == views.btn_cancel_product) {
            cleanFields();
        }
    }

    private boolean readForm() {
        if (Validator.anyBlank(views.txt_product_code, views.txt_product_name, views.txt_product_description,
                views.txt_product_unit_price) || views.cmb_product_category.getSelectedItem() == null) {
            Dialogs.warning("Todos los campos son obligatorios.");
            return false;
        }
        Integer code = Validator.positiveInt(views.txt_product_code.getText());
        if (code == null) {
            Dialogs.warning("El codigo debe ser un numero entero positivo.");
            views.txt_product_code.requestFocus();
            return false;
        }
        BigDecimal price = Validator.positiveMoney(views.txt_product_unit_price.getText());
        if (price == null) {
            Dialogs.warning("El precio de venta debe ser mayor que 0 y tener como maximo 2 decimales.");
            views.txt_product_unit_price.requestFocus();
            return false;
        }
        Object selected = views.cmb_product_category.getSelectedItem();
        if (!(selected instanceof DynamicComboBox)) {
            Dialogs.warning("Seleccione una categoria de la lista.");
            return false;
        }
        product = new Products();
        product.setCode(code);
        product.setName(Validator.text(views.txt_product_name));
        product.setDescription(Validator.text(views.txt_product_description));
        product.setUnit_price(price.doubleValue());
        product.setCategory_id(((DynamicComboBox) selected).getId());
        return true;
    }

    public void cleanFields() {
        views.txt_product_id.setText("");
        views.txt_product_code.setText("");
        views.txt_product_name.setText("");
        views.txt_product_description.setText("");
        views.txt_product_unit_price.setText("");
        views.products_table.clearSelection();
        views.btn_register_product.setEnabled(Session.isAdmin());
    }

    public void listAllProducts() {
        DefaultTableModel model = TableUtil.clear(views.products_table);
        List<Products> list = productsDao.listProductsQuery(views.txt_search_product.getText());
        for (Products p : list) {
            model.addRow(new Object[]{p.getId(), p.getCode(), p.getName(), p.getDescription(),
                Money.format(p.getUnit_price()), p.getProduct_quantity(), p.getCategory_name()});
        }
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.products_table) {
            int row = views.products_table.rowAtPoint(e.getPoint());
            if (row < 0) {
                return;
            }
            int id = Integer.parseInt(views.products_table.getValueAt(row, 0).toString());
            Products p = productsDao.searchProduct(id);
            if (p.getName() == null) {
                return;
            }
            views.txt_product_id.setText(String.valueOf(p.getId()));
            views.txt_product_code.setText(String.valueOf(p.getCode()));
            views.txt_product_name.setText(p.getName());
            views.txt_product_description.setText(p.getDescription());
            views.txt_product_unit_price.setText(Money.format(p.getUnit_price()));
            views.cmb_product_category.setSelectedItem(new DynamicComboBox(p.getCategory_id(), p.getCategory_name()));
            views.btn_register_product.setEnabled(false);
        } else if (e.getSource() == views.jLabelProducts) {
            views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
            cleanFields();
            listAllProducts();
        }
    }

    @Override
    public void keyTyped(KeyEvent e) {
    }

    @Override
    public void keyPressed(KeyEvent e) {
    }

    @Override
    public void keyReleased(KeyEvent e) {
        if (e.getSource() == views.txt_search_product) {
            listAllProducts();
        }
    }

    public void cleanTable() {
        TableUtil.clear(views.products_table);
    }
}
