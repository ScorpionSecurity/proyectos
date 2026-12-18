package Controllers;

import Models.DynamicComboBox;
import Models.Session;
import Models.Suppliers;
import Models.SuppliersDao;
import Utils.Dialogs;
import Utils.TableUtil;
import Utils.Validator;
import Views.SystemView;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.util.List;
import javax.swing.table.DefaultTableModel;

public class SuppliersController extends MouseAdapter implements ActionListener, KeyListener {

    private static final int TAB_INDEX = 5;

    private final Suppliers supplier;
    private final SuppliersDao supplierDao;
    private final SystemView views;

    public SuppliersController(Suppliers supplier, SuppliersDao supplierDao, SystemView views) {
        this.supplier = supplier;
        this.supplierDao = supplierDao;
        this.views = views;
        this.views.btn_register_supplier.addActionListener(this);
        this.views.suppliers_table.addMouseListener(this);
        this.views.txt_search_supplier.addKeyListener(this);
        this.views.btn_update_supplier.addActionListener(this);
        this.views.btn_delete_supplier.addActionListener(this);
        this.views.btn_cancel_supplier.addActionListener(this);
        this.views.jLabelSuppliers.addMouseListener(this);
        getSupplierName();
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (!Session.isAdmin()) {
            return;
        }
        if (e.getSource() == views.btn_register_supplier) {
            if (readForm() && supplierDao.registerSuppliersQuery(supplier)) {
                refresh();
                Dialogs.info("Proveedor registrado con exito.");
            }
        } else if (e.getSource() == views.btn_update_supplier) {
            Integer id = Validator.positiveInt(views.txt_supplier_id.getText());
            if (id == null) {
                Dialogs.warning("Seleccione un proveedor de la tabla para modificarlo.");
                return;
            }
            if (readForm()) {
                supplier.setId(id);
                if (supplierDao.updateSuppliersQuery(supplier)) {
                    refresh();
                    Dialogs.info("Proveedor modificado con exito.");
                }
            }
        } else if (e.getSource() == views.btn_delete_supplier) {
            int row = views.suppliers_table.getSelectedRow();
            if (row == -1) {
                Dialogs.warning("Seleccione el proveedor que desea eliminar.");
                return;
            }
            int id = Integer.parseInt(views.suppliers_table.getValueAt(row, 0).toString());
            String name = String.valueOf(views.suppliers_table.getValueAt(row, 1));
            if (Dialogs.confirm("¿Eliminar al proveedor \"" + name + "\"?") && supplierDao.deleteSuppliersQuery(id)) {
                refresh();
                Dialogs.info("Proveedor eliminado con exito.");
            }
        } else if (e.getSource() == views.btn_cancel_supplier) {
            cleanFields();
        }
    }

    private boolean readForm() {
        Object city = views.cmb_supplier_city.getSelectedItem();
        if (Validator.anyBlank(views.txt_supplier_name, views.txt_supplier_description, views.txt_supplier_address,
                views.txt_supplier_telephone, views.txt_supplier_email) || city == null) {
            Dialogs.warning("Todos los campos son obligatorios.");
            return false;
        }
        if (!Validator.isPhone(views.txt_supplier_telephone.getText())) {
            Dialogs.warning("El telefono solo puede contener numeros, espacios, +, - o parentesis (7 a 20 caracteres).");
            views.txt_supplier_telephone.requestFocus();
            return false;
        }
        if (!Validator.isEmail(views.txt_supplier_email.getText())) {
            Dialogs.warning("El correo electronico no es valido.");
            views.txt_supplier_email.requestFocus();
            return false;
        }
        supplier.setName(Validator.text(views.txt_supplier_name));
        supplier.setDescription(Validator.text(views.txt_supplier_description));
        supplier.setAddress(Validator.text(views.txt_supplier_address));
        supplier.setTelephone(Validator.text(views.txt_supplier_telephone));
        supplier.setEmail(Validator.text(views.txt_supplier_email));
        supplier.setCity(city.toString());
        return true;
    }

    private void refresh() {
        cleanFields();
        listAllSuppliers();
        getSupplierName();
    }

    public void cleanFields() {
        views.txt_supplier_id.setText("");
        views.txt_supplier_name.setText("");
        views.txt_supplier_description.setText("");
        views.txt_supplier_address.setText("");
        views.txt_supplier_telephone.setText("");
        views.txt_supplier_email.setText("");
        if (views.cmb_supplier_city.getItemCount() > 0) {
            views.cmb_supplier_city.setSelectedIndex(0);
        }
        views.btn_register_supplier.setEnabled(true);
        views.suppliers_table.clearSelection();
    }

    public void listAllSuppliers() {
        DefaultTableModel model = TableUtil.clear(views.suppliers_table);
        if (!Session.isAdmin()) {
            return;
        }
        List<Suppliers> list = supplierDao.listSuppiersQuery(views.txt_search_supplier.getText());
        for (Suppliers s : list) {
            model.addRow(new Object[]{s.getId(), s.getName(), s.getDescription(), s.getAddress(),
                s.getTelephone(), s.getEmail(), s.getCity()});
        }
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.suppliers_table) {
            int row = views.suppliers_table.rowAtPoint(e.getPoint());
            if (row < 0) {
                return;
            }
            views.txt_supplier_id.setText(String.valueOf(views.suppliers_table.getValueAt(row, 0)));
            views.txt_supplier_name.setText(String.valueOf(views.suppliers_table.getValueAt(row, 1)));
            views.txt_supplier_description.setText(String.valueOf(views.suppliers_table.getValueAt(row, 2)));
            views.txt_supplier_address.setText(String.valueOf(views.suppliers_table.getValueAt(row, 3)));
            views.txt_supplier_telephone.setText(String.valueOf(views.suppliers_table.getValueAt(row, 4)));
            views.txt_supplier_email.setText(String.valueOf(views.suppliers_table.getValueAt(row, 5)));
            views.cmb_supplier_city.setSelectedItem(String.valueOf(views.suppliers_table.getValueAt(row, 6)));
            views.btn_register_supplier.setEnabled(false);
        } else if (e.getSource() == views.jLabelSuppliers) {
            if (Session.isAdmin()) {
                views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
                cleanFields();
                listAllSuppliers();
            } else {
                views.jTabbedPane1.setEnabledAt(TAB_INDEX, false);
                views.jLabelSuppliers.setEnabled(false);
                Dialogs.warning("Solo un Administrador puede gestionar proveedores.");
            }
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
        if (e.getSource() == views.txt_search_supplier) {
            listAllSuppliers();
        }
    }

    public void cleanTable() {
        TableUtil.clear(views.suppliers_table);
    }

    /** Llena el combo de proveedores del modulo Compras. */
    public void getSupplierName() {
        views.cmb_purchase_supplier.removeAllItems();
        for (Suppliers s : supplierDao.listSuppiersQuery("")) {
            views.cmb_purchase_supplier.addItem(new DynamicComboBox(s.getId(), s.getName()));
        }
    }
}
