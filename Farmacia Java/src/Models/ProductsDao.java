package Models;

import Utils.Dialogs;
import Utils.Money;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;

public class ProductsDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    private static final String SELECT_WITH_CATEGORY =
            "SELECT pro.*, ca.name AS category_name FROM products pro "
            + "LEFT JOIN categories ca ON pro.category_id = ca.id ";

    //Registrar productos (el stock inicia en 0 y aumenta con las compras)
    public boolean registerProductsQuery(Products product) {
        String query = "INSERT INTO products (code, name, description, unit_price, product_quantity, "
                + "created, updated, category_id) VALUES (?,?,?,?,0,?,?,?)";
        Timestamp now = new Timestamp(System.currentTimeMillis());
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, product.getCode());
            pst.setString(2, product.getName());
            pst.setString(3, product.getDescription());
            pst.setBigDecimal(4, Money.of(product.getUnit_price()));
            pst.setTimestamp(5, now);
            pst.setTimestamp(6, now);
            pst.setInt(7, product.getCategory_id());
            pst.executeUpdate();
            return true;
        } catch (SQLException e) {
            Dialogs.dbError("registrar el producto", e);
            return false;
        }
    }

    //Listar Productos (filtro opcional por nombre o codigo)
    public List<Products> listProductsQuery(String value) {
        List<Products> list = new ArrayList<>();
        String filter = value == null ? "" : value.trim();
        String query = SELECT_WITH_CATEGORY
                + (filter.isEmpty() ? "" : "WHERE pro.name LIKE ? OR CAST(pro.code AS CHAR) LIKE ? ")
                + "ORDER BY pro.name";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            if (!filter.isEmpty()) {
                pst.setString(1, "%" + filter + "%");
                pst.setString(2, "%" + filter + "%");
            }
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    list.add(map(rs));
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar los productos", e);
        }
        return list;
    }

    private Products map(ResultSet rs) throws SQLException {
        Products product = new Products();
        product.setId(rs.getInt("id"));
        product.setCode(rs.getInt("code"));
        product.setName(rs.getString("name"));
        product.setDescription(rs.getString("description"));
        product.setUnit_price(rs.getDouble("unit_price"));
        product.setProduct_quantity(rs.getInt("product_quantity"));
        product.setCategory_id(rs.getInt("category_id"));
        product.setCategory_name(rs.getString("category_name"));
        return product;
    }

    //Modificar Producto
    public boolean updateProductQuery(Products product) {
        String query = "UPDATE products SET code = ?, name = ?, description = ?, "
                + "unit_price = ?, updated = ?, category_id = ? WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, product.getCode());
            pst.setString(2, product.getName());
            pst.setString(3, product.getDescription());
            pst.setBigDecimal(4, Money.of(product.getUnit_price()));
            pst.setTimestamp(5, new Timestamp(System.currentTimeMillis()));
            pst.setInt(6, product.getCategory_id());
            pst.setInt(7, product.getId());
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("modificar el producto", e);
            return false;
        }
    }

    //Eliminar Producto
    public boolean deleteProductQuery(int id) {
        String query = "DELETE FROM products WHERE id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            return pst.executeUpdate() > 0;
        } catch (SQLException e) {
            Dialogs.dbError("eliminar el producto", e);
            return false;
        }
    }

    //Buscar producto por id
    public Products searchProduct(int id) {
        String query = SELECT_WITH_CATEGORY + "WHERE pro.id = ?";
        Products product = new Products();
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            try (ResultSet rs = pst.executeQuery()) {
                if (rs.next()) {
                    product = map(rs);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("buscar el producto", e);
        }
        return product;
    }

    //Buscar producto por codigo
    public Products searchCode(int code) {
        String query = SELECT_WITH_CATEGORY + "WHERE pro.code = ?";
        Products product = new Products();
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, code);
            try (ResultSet rs = pst.executeQuery()) {
                if (rs.next()) {
                    product = map(rs);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("buscar el producto", e);
        }
        return product;
    }

    //Traer la cantidad en existencia de un producto
    public Products searchId(int id) {
        return searchProduct(id);
    }
}
