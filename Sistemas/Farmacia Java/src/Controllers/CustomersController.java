package Controllers;

import Models.Customers;
import Models.CustomersDao;
import Models.Session;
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

public class CustomersController extends MouseAdapter implements ActionListener, KeyListener {

    private static final int TAB_INDEX = 3;

    private final Customers customer;
    private final CustomersDao customersDao;
    private final SystemView views;

    public CustomersController(Customers customer, CustomersDao customersDao, SystemView views) {
        this.customer = customer;
        this.customersDao = customersDao;
        this.views = views;
        this.views.btn_register_customer.addActionListener(this);
        this.views.customers_table.addMouseListener(this);
        this.views.txt_search_customers.addKeyListener(this);
        this.views.btn_update_customer.addActionListener(this);
        this.views.btn_delete_customer.addActionListener(this);
        this.views.btn_cancel_customer.addActionListener(this);
        this.views.jLabelCustomers.addMouseListener(this);
        // Solo el Administrador puede eliminar clientes
        this.views.btn_delete_customer.setEnabled(Session.isAdmin());
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (e.getSource() == views.btn_register_customer) {
            if (readForm()) {
                if (customersDao.registerCustomersQuery(customer)) {
                    cleanFields();
                    listAllCustomers();
                    Dialogs.info("Cliente registrado con exito.");
                }
            }
        } else if (e.getSource() == views.btn_update_customer) {
            if (views.txt_customer_id.isEditable() || Validator.isBlank(views.txt_customer_id.getText())) {
                Dialogs.warning("Seleccione un cliente de la tabla para modificarlo.");
                return;
            }
            if (readForm() && customersDao.updateCustomersQuery(customer)) {
                cleanFields();
                listAllCustomers();
                Dialogs.info("Datos del cliente modificados con exito.");
            }
        } else if (e.getSource() == views.btn_delete_customer) {
            if (!Session.isAdmin()) {
                Dialogs.warning("Solo un Administrador puede eliminar clientes.");
                return;
            }
            int row = views.customers_table.getSelectedRow();
            if (row == -1) {
                Dialogs.warning("Seleccione el cliente que desea eliminar.");
                return;
            }
            int id = Integer.parseInt(views.customers_table.getValueAt(row, 0).toString());
            String name = String.valueOf(views.customers_table.getValueAt(row, 1));
            if (Dialogs.confirm("¿Eliminar al cliente \"" + name + "\"?") && customersDao.deleteCustomersQuery(id)) {
                cleanFields();
                listAllCustomers();
                Dialogs.info("Cliente eliminado con exito.");
            }
        } else if (e.getSource() == views.btn_cancel_customer) {
            cleanFields();
        }
    }

    /** Valida el formulario y copia los datos al modelo. */
    private boolean readForm() {
        if (Validator.anyBlank(views.txt_customer_id, views.txt_customer_fullname, views.txt_customer_address,
                views.txt_customer_telephone, views.txt_customer_email)) {
            Dialogs.warning("Todos los campos son obligatorios.");
            return false;
        }
        Integer id = Validator.positiveInt(views.txt_customer_id.getText());
        if (id == null) {
            Dialogs.warning("La identificacion debe ser un numero entero positivo.");
            views.txt_customer_id.requestFocus();
            return false;
        }
        if (!Validator.isPhone(views.txt_customer_telephone.getText())) {
            Dialogs.warning("El telefono solo puede contener numeros, espacios, +, - o parentesis (7 a 20 caracteres).");
            views.txt_customer_telephone.requestFocus();
            return false;
        }
        if (!Validator.isEmail(views.txt_customer_email.getText())) {
            Dialogs.warning("El correo electronico no es valido.");
            views.txt_customer_email.requestFocus();
            return false;
        }
        customer.setId(id);
        customer.setFull_name(Validator.text(views.txt_customer_fullname));
        customer.setAddress(Validator.text(views.txt_customer_address));
        customer.setTelephone(Validator.text(views.txt_customer_telephone));
        customer.setEmal(Validator.text(views.txt_customer_email));
        return true;
    }

    public void cleanFields() {
        views.txt_customer_id.setText("");
        views.txt_customer_id.setEditable(true);
        views.txt_customer_fullname.setText("");
        views.txt_customer_address.setText("");
        views.txt_customer_telephone.setText("");
        views.txt_customer_email.setText("");
        views.btn_register_customer.setEnabled(true);
        views.customers_table.clearSelection();
    }

    public void listAllCustomers() {
        DefaultTableModel model = TableUtil.clear(views.customers_table);
        List<Customers> list = customersDao.listCustomersQuery(views.txt_search_customers.getText());
        for (Customers c : list) {
            model.addRow(new Object[]{c.getId(), c.getFull_name(), c.getAddress(), c.getTelephone(), c.getEmal()});
        }
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.customers_table) {
            int row = views.customers_table.rowAtPoint(e.getPoint());
            if (row < 0) {
                return;
            }
            views.txt_customer_id.setText(String.valueOf(views.customers_table.getValueAt(row, 0)));
            views.txt_customer_fullname.setText(String.valueOf(views.customers_table.getValueAt(row, 1)));
            views.txt_customer_address.setText(String.valueOf(views.customers_table.getValueAt(row, 2)));
            views.txt_customer_telephone.setText(String.valueOf(views.customers_table.getValueAt(row, 3)));
            views.txt_customer_email.setText(String.valueOf(views.customers_table.getValueAt(row, 4)));
            views.btn_register_customer.setEnabled(false);
            views.txt_customer_id.setEditable(false);
        } else if (e.getSource() == views.jLabelCustomers) {
            views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
            cleanFields();
            listAllCustomers();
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
        if (e.getSource() == views.txt_search_customers) {
            listAllCustomers();
        }
    }

    public void cleanTable() {
        TableUtil.clear(views.customers_table);
    }
}
