package Models;

import Utils.Dialogs;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;

public class CategoriesDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    //Registrar Categoria
    public boolean registerCategoryQuery(Categories category) {
        String query = "INSERT INTO categories (name, created, updated) VALUES (?,?,?)";
        Timestamp now = new Timestamp(System.currentTimeMillis());
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, category.getName());
            pst.setTimestamp(2, now);
            pst.setTimestamp(3, now);
            pst.executeUpdate();
            return true;
        } catch (SQLException e) {
            Dialogs.dbError("registrar la categoria", e);
            return false;
        }
    }

    //Listar Categorias (filtro opcional por nombre)
    public List<Categories> listCategoriesQuery(String value) {
        List<Categories> list = new ArrayList<>();
        String filter = value == null ? "" : value.trim();
        String query = filter.isEmpty()
                ? "SELECT id, name FROM categories ORDER BY name"
                : "SELECT id, name FROM categories WHERE name LIKE ? ORDER BY name";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            if (!filter.isEmpty()) {
                pst.setString(1, "%" + filter + "%");
            }
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    Categories category = new Categories();
                    category.setId(rs.getInt("id"));
                    category.setName(rs.getString("name"));
                    list.add(category);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar las categorias", e);
        }
        return list;
    }

    //Modificar categoria
    public boolean updateCategoryQuery(Categories category) {
        String query = "UPDATE categories SET name = ?, updated = ? WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setString(1, category.getName());
            pst.setTimestamp(2, new Timestamp(System.currentTimeMillis()));
            pst.setInt(3, category.getId());
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("modificar la categoria", e);
            return false;
        }
    }

    //Eliminar Categoria
    public boolean deleteCategoriesQuery(int id) {
        String query = "DELETE FROM categories WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("eliminar la categoria", e);
            return false;
        }
    }
}
