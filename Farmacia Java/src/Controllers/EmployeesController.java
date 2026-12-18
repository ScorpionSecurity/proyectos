package Controllers;

import Models.Employees;
import Models.EmployeesDao;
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
import javax.swing.JOptionPane;
import javax.swing.JPasswordField;
import javax.swing.table.DefaultTableModel;

public class EmployeesController extends MouseAdapter implements ActionListener, KeyListener {

    private static final int TAB_INDEX = 4;
    public static final int MIN_PASSWORD_LENGTH = 6;

    private final Employees employee;
    private final EmployeesDao employeeDao;
    private final SystemView views;

    public EmployeesController(Employees employee, EmployeesDao employeeDao, SystemView views) {
        this.employee = employee;
        this.employeeDao = employeeDao;
        this.views = views;
        this.views.btn_register_employee.addActionListener(this);
        this.views.employees_table.addMouseListener(this);
        this.views.txt_search_employee.addKeyListener(this);
        this.views.btn_update_employee.addActionListener(this);
        this.views.btn_delete_employee.addActionListener(this);
        this.views.btn_cancel_employee.addActionListener(this);
        this.views.btn_modify_data.addActionListener(this);
        this.views.jLabelEmployees.addMouseListener(this);
        this.views.txt_employee_password.setToolTipText(
                "Al modificar un empleado, deje este campo vacio para conservar su contraseña.");
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (e.getSource() == views.btn_modify_data) {
            changeOwnPassword();
            return;
        }
        if (!Session.isAdmin()) {
            return;
        }
        if (e.getSource() == views.btn_register_employee) {
            String password = String.valueOf(views.txt_employee_password.getPassword());
            if (password.isEmpty()) {
                Dialogs.warning("La contraseña es obligatoria para un empleado nuevo.");
                return;
            }
            if (readForm(password) && employeeDao.registerEmployeeQuery(employee)) {
                cleanFields();
                listAllEmployees();
                Dialogs.info("Empleado registrado con exito.");
            }
        } else if (e.getSource() == views.btn_update_employee) {
            if (views.txt_employee_id.isEditable() || Validator.isBlank(views.txt_employee_id.getText())) {
                Dialogs.warning("Seleccione un empleado de la tabla para modificarlo.");
                return;
            }
            String password = String.valueOf(views.txt_employee_password.getPassword());
            if (!readForm(password)) {
                return;
            }
            if (employee.getId() == Session.getId() && !Session.ROLE_ADMIN.equals(employee.getRol())) {
                Dialogs.warning("No puede quitarse a si mismo el rol de Administrador.");
                return;
            }
            if (employeeDao.updateEmployeeQuery(employee)) {
                cleanFields();
                listAllEmployees();
                Dialogs.info("Datos del empleado modificados con exito.");
            }
        } else if (e.getSource() == views.btn_delete_employee) {
            int row = views.employees_table.getSelectedRow();
            if (row == -1) {
                Dialogs.warning("Seleccione el empleado que desea eliminar.");
                return;
            }
            int id = Integer.parseInt(views.employees_table.getValueAt(row, 0).toString());
            String name = String.valueOf(views.employees_table.getValueAt(row, 1));
            String rol = String.valueOf(views.employees_table.getValueAt(row, 6));
            if (id == Session.getId()) {
                Dialogs.warning("No puede eliminar al usuario con el que inicio sesion.");
                return;
            }
            if (Session.ROLE_ADMIN.equals(rol) && employeeDao.countAdmins() <= 1) {
                Dialogs.warning("No puede eliminar al unico Administrador del sistema.");
                return;
            }
            if (Dialogs.confirm("¿Eliminar al empleado \"" + name + "\"?") && employeeDao.deleteEmployeeQuery(id)) {
                cleanFields();
                listAllEmployees();
                Dialogs.info("Empleado eliminado con exito.");
            }
        } else if (e.getSource() == views.btn_cancel_employee) {
            cleanFields();
        }
    }

    private boolean readForm(String password) {
        if (Validator.anyBlank(views.txt_employee_id, views.txt_employee_fullname, views.txt_employee_username,
                views.txt_employee_address, views.txt_employee_telephone, views.txt_employee_email)
                || views.cmb_rol.getSelectedItem() == null) {
            Dialogs.warning("Todos los campos son obligatorios.");
            return false;
        }
        Integer id = Validator.positiveInt(views.txt_employee_id.getText());
        if (id == null) {
            Dialogs.warning("La identificacion debe ser un numero entero positivo.");
            views.txt_employee_id.requestFocus();
            return false;
        }
        if (Validator.text(views.txt_employee_username).contains(" ")) {
            Dialogs.warning("El nombre de usuario no puede contener espacios.");
            views.txt_employee_username.requestFocus();
            return false;
        }
        if (!Validator.isPhone(views.txt_employee_telephone.getText())) {
            Dialogs.warning("El telefono solo puede contener numeros, espacios, +, - o parentesis (7 a 20 caracteres).");
            views.txt_employee_telephone.requestFocus();
            return false;
        }
        if (!Validator.isEmail(views.txt_employee_email.getText())) {
            Dialogs.warning("El correo electronico no es valido.");
            views.txt_employee_email.requestFocus();
            return false;
        }
        if (!password.isEmpty() && password.length() < MIN_PASSWORD_LENGTH) {
            Dialogs.warning("La contraseña debe tener al menos " + MIN_PASSWORD_LENGTH + " caracteres.");
            views.txt_employee_password.requestFocus();
            return false;
        }
        employee.setId(id);
        employee.setFull_name(Validator.text(views.txt_employee_fullname));
        employee.setUsername(Validator.text(views.txt_employee_username));
        employee.setAddress(Validator.text(views.txt_employee_address));
        employee.setTelephone(Validator.text(views.txt_employee_telephone));
        employee.setEmail(Validator.text(views.txt_employee_email));
        employee.setPassword(password);
        employee.setRol(views.cmb_rol.getSelectedItem().toString());
        return true;
    }

    /** Cambio de contraseña del usuario actual (pestaña Perfil). */
    private void changeOwnPassword() {
        String password = String.valueOf(views.txt_password_modify.getPassword());
        String confirm = String.valueOf(views.txt_password_midify_confirm.getPassword());
        if (password.isEmpty() || confirm.isEmpty()) {
            Dialogs.warning("Escriba la nueva contraseña y su confirmacion.");
            return;
        }
        if (!password.equals(confirm)) {
            Dialogs.warning("Las contraseñas no coinciden.");
            return;
        }
        if (password.length() < MIN_PASSWORD_LENGTH) {
            Dialogs.warning("La contraseña debe tener al menos " + MIN_PASSWORD_LENGTH + " caracteres.");
            return;
        }
        JPasswordField current = new JPasswordField();
        int option = JOptionPane.showConfirmDialog(views, new Object[]{"Contraseña actual:", current},
                "Confirmar identidad", JOptionPane.OK_CANCEL_OPTION, JOptionPane.QUESTION_MESSAGE);
        if (option != JOptionPane.OK_OPTION) {
            return;
        }
        if (employeeDao.updateEmployeePassword(Session.getId(), String.valueOf(current.getPassword()), password)) {
            views.txt_password_modify.setText("");
            views.txt_password_midify_confirm.setText("");
            Dialogs.info("La contraseña se modifico correctamente.");
        }
    }

    public void listAllEmployees() {
        DefaultTableModel model = TableUtil.clear(views.employees_table);
        if (!Session.isAdmin()) {
            return;
        }
        List<Employees> list = employeeDao.listEmployeesQuery(views.txt_search_employee.getText());
        for (Employees emp : list) {
            model.addRow(new Object[]{emp.getId(), emp.getFull_name(), emp.getUsername(), emp.getAddress(),
                emp.getTelephone(), emp.getEmail(), emp.getRol()});
        }
    }

    public void cleanFields() {
        views.txt_employee_id.setText("");
        views.txt_employee_id.setEditable(true);
        views.txt_employee_fullname.setText("");
        views.txt_employee_username.setText("");
        views.txt_employee_address.setText("");
        views.txt_employee_telephone.setText("");
        views.txt_employee_email.setText("");
        views.txt_employee_password.setText("");
        views.txt_employee_password.setEnabled(true);
        if (views.cmb_rol.getItemCount() > 0) {
            views.cmb_rol.setSelectedIndex(0);
        }
        views.btn_register_employee.setEnabled(true);
        views.employees_table.clearSelection();
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.employees_table) {
            int row = views.employees_table.rowAtPoint(e.getPoint());
            if (row < 0) {
                return;
            }
            views.txt_employee_id.setText(String.valueOf(views.employees_table.getValueAt(row, 0)));
            views.txt_employee_fullname.setText(String.valueOf(views.employees_table.getValueAt(row, 1)));
            views.txt_employee_username.setText(String.valueOf(views.employees_table.getValueAt(row, 2)));
            views.txt_employee_address.setText(String.valueOf(views.employees_table.getValueAt(row, 3)));
            views.txt_employee_telephone.setText(String.valueOf(views.employees_table.getValueAt(row, 4)));
            views.txt_employee_email.setText(String.valueOf(views.employees_table.getValueAt(row, 5)));
            views.cmb_rol.setSelectedItem(String.valueOf(views.employees_table.getValueAt(row, 6)));
            views.txt_employee_password.setText("");
            views.txt_employee_id.setEditable(false);
            views.btn_register_employee.setEnabled(false);
        } else if (e.getSource() == views.jLabelEmployees) {
            if (Session.isAdmin()) {
                views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
                cleanFields();
                listAllEmployees();
            } else {
                views.jTabbedPane1.setEnabledAt(TAB_INDEX, false);
                views.jLabelEmployees.setEnabled(false);
                Dialogs.warning("Solo un Administrador puede gestionar empleados.");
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
        if (e.getSource() == views.txt_search_employee) {
            listAllEmployees();
        }
    }

    public void cleanTable() {
        TableUtil.clear(views.employees_table);
    }
}
