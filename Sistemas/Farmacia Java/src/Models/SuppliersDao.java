package Models;

import Utils.Dialogs;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;

public class SuppliersDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    //Registrar Proveedor
    public boolean registerSuppliersQuery(Suppliers supplier) {
        String query = "INSERT INTO suppliers (name, description, address, telephone, email, city, created, updated) "
                + "VALUES (?,?,?,?,?,?,?,?)";
        Timestamp now = new Timestamp(System.currentTimeMillis());
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, supplier.getName());
            pst.setString(2, supplier.getDescription());
            pst.setString(3, supplier.getAddress());
            pst.setString(4, supplier.getTelephone());
            pst.setString(5, supplier.getEmail());
            pst.setString(6, supplier.getCity());
            pst.setTimestamp(7, now);
            pst.setTimestamp(8, now);
            pst.executeUpdate();
            return true;
        } catch (SQLException e) {
            Dialogs.dbError("registrar el proveedor", e);
            return false;
        }
    }

    //Listar Proveedores (filtro opcional por nombre)
    public List<Suppliers> listSuppiersQuery(String value) {
        List<Suppliers> list = new ArrayList<>();
        String filter = value == null ? "" : value.trim();
        String query = filter.isEmpty()
                ? "SELECT * FROM suppliers ORDER BY name"
                : "SELECT * FROM suppliers WHERE name LIKE ? ORDER BY name";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            if (!filter.isEmpty()) {
                pst.setString(1, "%" + filter + "%");
            }
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    Suppliers supplier = new Suppliers();
                    supplier.setId(rs.getInt("id"));
                    supplier.setName(rs.getString("name"));
                    supplier.setDescription(rs.getString("description"));
                    supplier.setAddress(rs.getString("address"));
                    supplier.setTelephone(rs.getString("telephone"));
                    supplier.setEmail(rs.getString("email"));
                    supplier.setCity(rs.getString("city"));
                    list.add(supplier);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar los proveedores", e);
        }
        return list;
    }

    //Modificar Proveedor
    public boolean updateSuppliersQuery(Suppliers supplier) {
        String query = "UPDATE suppliers SET name = ?, description = ?, address = ?, "
                + "telephone = ?, email = ?, city = ?, updated = ? WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, supplier.getName());
            pst.setString(2, supplier.getDescription());
            pst.setString(3, supplier.getAddress());
            pst.setString(4, supplier.getTelephone());
            pst.setString(5, supplier.getEmail());
            pst.setString(6, supplier.getCity());
            pst.setTimestamp(7, new Timestamp(System.currentTimeMillis()));
            pst.setInt(8, supplier.getId());
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("modificar el proveedor", e);
            return false;
        }
    }

    //Eliminar Proveedor
    public boolean deleteSuppliersQuery(int id) {
        String query = "DELETE FROM suppliers WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("eliminar el proveedor", e);
            return false;
        }
    }
}
