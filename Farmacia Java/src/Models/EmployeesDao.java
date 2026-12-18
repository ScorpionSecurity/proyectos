package Models;

import Utils.Dialogs;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;
import java.util.logging.Level;
import java.util.logging.Logger;

public class EmployeesDao {

    private static final Logger LOG = Logger.getLogger("Farmacia");
    private final ConnectionMySQL cn = new ConnectionMySQL();

    /**
     * Valida usuario y contraseña.
     *
     * @return el empleado autenticado, o null si las credenciales no coinciden
     * @throws SQLException si no hay conexion con la base de datos
     */
    public Employees loginQuery(String username, String password) throws SQLException {
        String query = "SELECT * FROM employees WHERE username = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, username);
            try (ResultSet rs = pst.executeQuery()) {
                if (!rs.next()) {
                    return null;
                }
                String stored = rs.getString("password");
                if (!PasswordUtil.verify(password, stored)) {
                    return null;
                }
                Employees employee = new Employees();
                employee.setId(rs.getInt("id"));
                employee.setFull_name(rs.getString("full_name"));
                employee.setUsername(rs.getString("username"));
                employee.setAddress(rs.getString("address"));
                employee.setTelephone(rs.getString("telephone"));
                employee.setEmail(rs.getString("email"));
                employee.setRol(rs.getString("rol"));
                // Migracion automatica: si la contraseña estaba en texto plano se cifra ahora
                if (!PasswordUtil.isHashed(stored)) {
                    upgradePassword(conn, employee.getId(), password);
                }
                return employee;
            }
        }
    }

    private void upgradePassword(Connection conn, int id, String password) {
        try (PreparedStatement pst = conn.prepareStatement("UPDATE employees SET password = ? WHERE id = ?")) {
            pst.setString(1, PasswordUtil.hash(password));
            pst.setInt(2, id);
            pst.executeUpdate();
        } catch (SQLException e) {
            LOG.log(Level.WARNING, "No se pudo cifrar la contraseña del empleado " + id, e);
        }
    }

    //Registrar Empleado (la contraseña se guarda cifrada)
    public boolean registerEmployeeQuery(Employees employee) {
        String query = "INSERT INTO employees (id, full_name, username, address, telephone, email, "
                + "password, rol, created, updated) VALUES (?,?,?,?,?,?,?,?,?,?)";
        Timestamp now = new Timestamp(System.currentTimeMillis());
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, employee.getId());
            pst.setString(2, employee.getFull_name());
            pst.setString(3, employee.getUsername());
            pst.setString(4, employee.getAddress());
            pst.setString(5, employee.getTelephone());
            pst.setString(6, employee.getEmail());
            pst.setString(7, PasswordUtil.hash(employee.getPassword()));
            pst.setString(8, employee.getRol());
            pst.setTimestamp(9, now);
            pst.setTimestamp(10, now);
            pst.executeUpdate();
            return true;
        } catch (SQLException e) {
            Dialogs.dbError("registrar el empleado", e);
            return false;
        }
    }

    //Listar Empleados (filtro opcional por identificacion, nombre o usuario)
    public List<Employees> listEmployeesQuery(String value) {
        List<Employees> list = new ArrayList<>();
        String filter = value == null ? "" : value.trim();
        String query = filter.isEmpty()
                ? "SELECT * FROM employees ORDER BY rol, full_name"
                : "SELECT * FROM employees WHERE CAST(id AS CHAR) LIKE ? OR full_name LIKE ? "
                + "OR username LIKE ? ORDER BY rol, full_name";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            if (!filter.isEmpty()) {
                String like = "%" + filter + "%";
                pst.setString(1, like);
                pst.setString(2, like);
                pst.setString(3, like);
            }
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    Employees employee = new Employees();
                    employee.setId(rs.getInt("id"));
                    employee.setFull_name(rs.getString("full_name"));
                    employee.setUsername(rs.getString("username"));
                    employee.setAddress(rs.getString("address"));
                    employee.setTelephone(rs.getString("telephone"));
                    employee.setEmail(rs.getString("email"));
                    employee.setRol(rs.getString("rol"));
                    list.add(employee);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar los empleados", e);
        }
        return list;
    }

    //Modificar Empleado (si se escribe una contraseña nueva tambien se actualiza)
    public boolean updateEmployeeQuery(Employees employee) {
        boolean changePassword = employee.getPassword() != null && !employee.getPassword().isEmpty();
        String query = "UPDATE employees SET full_name = ?, username = ?, address = ?, telephone = ?, "
                + "email = ?, rol = ?, updated = ?" + (changePassword ? ", password = ?" : "") + " WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            int i = 1;
            pst.setString(i++, employee.getFull_name());
            pst.setString(i++, employee.getUsername());
            pst.setString(i++, employee.getAddress());
            pst.setString(i++, employee.getTelephone());
            pst.setString(i++, employee.getEmail());
            pst.setString(i++, employee.getRol());
            pst.setTimestamp(i++, new Timestamp(System.currentTimeMillis()));
            if (changePassword) {
                pst.setString(i++, PasswordUtil.hash(employee.getPassword()));
            }
            pst.setInt(i, employee.getId());
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("modificar el empleado", e);
            return false;
        }
    }

    //Eliminar Empleado
    public boolean deleteEmployeeQuery(int id) {
        String query = "DELETE FROM employees WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("eliminar el empleado", e);
            return false;
        }
    }

    /** Numero de administradores registrados (para no dejar el sistema sin ninguno). */
    public int countAdmins() {
        String query = "SELECT COUNT(*) FROM employees WHERE rol = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, Session.ROLE_ADMIN);
            try (ResultSet rs = pst.executeQuery()) {
                return rs.next() ? rs.getInt(1) : 0;
            }
        } catch (SQLException e) {
            Dialogs.dbError("contar los administradores", e);
            return -1;
        }
    }

    /** Cambia la contraseña del empleado indicado verificando la contraseña actual. */
    public boolean updateEmployeePassword(int id, String currentPassword, String newPassword) {
        String select = "SELECT password FROM employees WHERE id = ?";
        String update = "UPDATE employees SET password = ?, updated = ? WHERE id = ?";
        try (Connection conn = cn.getConnection()) {
            try (PreparedStatement pst = conn.prepareStatement(select)) {
                pst.setInt(1, id);
                try (ResultSet rs = pst.executeQuery()) {
                    if (!rs.next() || !PasswordUtil.verify(currentPassword, rs.getString("password"))) {
                        Dialogs.warning("La contraseña actual no es correcta.");
                        return false;
                    }
                }
            }
            try (PreparedStatement pst = conn.prepareStatement(update)) {
                pst.setString(1, PasswordUtil.hash(newPassword));
                pst.setTimestamp(2, new Timestamp(System.currentTimeMillis()));
                pst.setInt(3, id);
                return pst.executeUpdate() > 0;
            }
        } catch (SQLException e) {
            Dialogs.dbError("cambiar la contraseña", e);
            return false;
        }
    }
}
