package Controllers;

import Models.Employees;
import Models.EmployeesDao;
import Models.Session;
import Utils.Dialogs;
import Views.LoginView;
import Views.SystemView;
import java.awt.Cursor;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.sql.SQLException;
import java.util.Arrays;

public class LoginController implements ActionListener {

    private static final int MAX_ATTEMPTS = 5;

    private final EmployeesDao employees_dao;
    private final LoginView login_view;
    private int failedAttempts = 0;

    public LoginController(Employees employee, EmployeesDao employees_dao, LoginView login_view) {
        this.employees_dao = employees_dao;
        this.login_view = login_view;
        this.login_view.btn_enter.addActionListener(this);
        // Enter en usuario pasa al password; Enter en password inicia sesion
        this.login_view.txt_userName.addActionListener(e -> login_view.txt_password.requestFocusInWindow());
        this.login_view.txt_password.addActionListener(this);
        this.login_view.getRootPane().setDefaultButton(login_view.btn_enter);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (e.getSource() != login_view.btn_enter && e.getSource() != login_view.txt_password) {
            return;
        }
        String user = login_view.txt_userName.getText().trim();
        char[] passChars = login_view.txt_password.getPassword();
        String pass = String.valueOf(passChars);
        Arrays.fill(passChars, '\0');

        if (user.isEmpty() || pass.isEmpty()) {
            Dialogs.warning("Escriba su usuario y su contraseña.");
            return;
        }
        if (failedAttempts >= MAX_ATTEMPTS) {
            Dialogs.error("Demasiados intentos fallidos. Cierre y vuelva a abrir el programa.");
            return;
        }

        login_view.setCursor(Cursor.getPredefinedCursor(Cursor.WAIT_CURSOR));
        try {
            Employees employee = employees_dao.loginQuery(user, pass);
            if (employee == null) {
                failedAttempts++;
                login_view.txt_password.setText("");
                login_view.txt_password.requestFocusInWindow();
                Dialogs.warning("Usuario o contraseña incorrectos. Intentos restantes: "
                        + (MAX_ATTEMPTS - failedAttempts));
                return;
            }
            Session.start(employee);
            SystemView system = new SystemView();
            system.setVisible(true);
            login_view.dispose();
        } catch (SQLException ex) {
            Dialogs.dbError("iniciar sesion", ex);
        } finally {
            login_view.setCursor(Cursor.getDefaultCursor());
        }
    }
}
