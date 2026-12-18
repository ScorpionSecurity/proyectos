package Models;

import Utils.Dialogs;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;

public class CustomersDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    //Registrar Cliente
    public boolean registerCustomersQuery(Customers customer) {
        String query = "INSERT INTO customers (id, full_name, address, telephone, email, created, updated) "
                + "VALUES (?,?,?,?,?,?,?)";
        Timestamp now = new Timestamp(System.currentTimeMillis());
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, customer.getId());
            pst.setString(2, customer.getFull_name());
            pst.setString(3, customer.getAddress());
            pst.setString(4, customer.getTelephone());
            pst.setString(5, customer.getEmal());
            pst.setTimestamp(6, now);
            pst.setTimestamp(7, now);
            pst.executeUpdate();
            return true;
        } catch (SQLException e) {
            Dialogs.dbError("registrar el cliente", e);
            return false;
        }
    }

    //Listar clientes (filtro opcional por identificacion o nombre)
    public List<Customers> listCustomersQuery(String value) {
        List<Customers> list = new ArrayList<>();
        String filter = value == null ? "" : value.trim();
        String query = filter.isEmpty()
                ? "SELECT * FROM customers ORDER BY full_name"
                : "SELECT * FROM customers WHERE CAST(id AS CHAR) LIKE ? OR full_name LIKE ? ORDER BY full_name";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            if (!filter.isEmpty()) {
                pst.setString(1, "%" + filter + "%");
                pst.setString(2, "%" + filter + "%");
            }
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    Customers customer = new Customers();
                    customer.setId(rs.getInt("id"));
                    customer.setFull_name(rs.getString("full_name"));
                    customer.setAddress(rs.getString("address"));
                    customer.setTelephone(rs.getString("telephone"));
                    customer.setEmal(rs.getString("email"));
                    list.add(customer);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar los clientes", e);
        }
        return list;
    }

    //Modificar Cliente
    public boolean updateCustomersQuery(Customers customer) {
        String query = "UPDATE customers SET full_name = ?, address = ?, telephone = ?, "
                + "email = ?, updated = ? WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, customer.getFull_name());
            pst.setString(2, customer.getAddress());
            pst.setString(3, customer.getTelephone());
            pst.setString(4, customer.getEmal());
            pst.setTimestamp(5, new Timestamp(System.currentTimeMillis()));
            pst.setInt(6, customer.getId());
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("modificar el cliente", e);
            return false;
        }
    }

    //Eliminar Cliente
    public boolean deleteCustomersQuery(int id) {
        String query = "DELETE FROM customers WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("eliminar el cliente", e);
            return false;
        }
    }

    //Buscar cliente por identificacion
    public Customers searchCustomer(int id) {
        String query = "SELECT id, full_name FROM customers WHERE id = ?";
        Customers customer = new Customers();
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            try (ResultSet rs = pst.executeQuery()) {
                if (rs.next()) {
                    customer.setId(rs.getInt("id"));
                    customer.setFull_name(rs.getString("full_name"));
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("buscar el cliente", e);
        }
        return customer;
    }
}
