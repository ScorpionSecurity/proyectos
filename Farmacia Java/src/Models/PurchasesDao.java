package Models;

import Utils.Dialogs;
import java.math.BigDecimal;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.sql.Timestamp;
import java.util.ArrayList;
import java.util.List;

public class PurchasesDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    /**
     * Registra una compra completa en una sola transaccion: cabecera, detalles
     * y aumento de inventario.
     *
     * @return numero de factura de compra generado
     */
    public int registerPurchase(int supplierId, int employeeId, List<LineItem> items)
            throws SQLException, BusinessException {
        if (items == null || items.isEmpty()) {
            throw new BusinessException("La compra no tiene productos.");
        }
        BigDecimal total = BigDecimal.ZERO;
        for (LineItem item : items) {
            total = total.add(item.getSubtotal());
        }
        String insertPurchase = "INSERT INTO purchases (supplier_id, employee_id, total, created) VALUES (?,?,?,?)";
        String insertDetail = "INSERT INTO purchase_details (purchase_id, purchase_price, purchase_amount, "
                + "purchase_subtotal, product_id) VALUES (?,?,?,?,?)";
        String addStock = "UPDATE products SET product_quantity = product_quantity + ?, updated = ? WHERE id = ?";

        try (Connection conn = cn.getConnection()) {
            conn.setAutoCommit(false);
            try {
                Timestamp now = new Timestamp(System.currentTimeMillis());
                int purchaseId;
                try (PreparedStatement pst = conn.prepareStatement(insertPurchase, Statement.RETURN_GENERATED_KEYS)) {
                    pst.setInt(1, supplierId);
                    pst.setInt(2, employeeId);
                    pst.setBigDecimal(3, total);
                    pst.setTimestamp(4, now);
                    pst.executeUpdate();
                    try (ResultSet keys = pst.getGeneratedKeys()) {
                        if (!keys.next()) {
                            throw new SQLException("No se obtuvo el numero de compra generado");
                        }
                        purchaseId = keys.getInt(1);
                    }
                }
                try (PreparedStatement detail = conn.prepareStatement(insertDetail);
                     PreparedStatement stock = conn.prepareStatement(addStock)) {
                    for (LineItem item : items) {
                        detail.setInt(1, purchaseId);
                        detail.setBigDecimal(2, item.getPrice());
                        detail.setInt(3, item.getQuantity());
                        detail.setBigDecimal(4, item.getSubtotal());
                        detail.setInt(5, item.getProductId());
                        detail.addBatch();

                        stock.setInt(1, item.getQuantity());
                        stock.setTimestamp(2, now);
                        stock.setInt(3, item.getProductId());
                        if (stock.executeUpdate() == 0) {
                            throw new BusinessException("El producto \"" + item.getProductName() + "\" ya no existe.");
                        }
                    }
                    detail.executeBatch();
                }
                conn.commit();
                return purchaseId;
            } catch (SQLException | BusinessException | RuntimeException e) {
                conn.rollback();
                throw e;
            }
        }
    }

    //Listar todas las compras realizadas (reporte)
    public List<Purchases> listAllPurchasesQuery() {
        List<Purchases> list = new ArrayList<>();
        String query = "SELECT pu.id, pu.total, DATE_FORMAT(pu.created, '%d/%m/%Y %H:%i') AS created, "
                + "su.name AS supplier_name FROM purchases pu "
                + "INNER JOIN suppliers su ON pu.supplier_id = su.id ORDER BY pu.id DESC";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query);
             ResultSet rs = pst.executeQuery()) {
            while (rs.next()) {
                Purchases purchase = new Purchases();
                purchase.setId(rs.getInt("id"));
                purchase.setSupplier_name_product(rs.getString("supplier_name"));
                purchase.setTotal(rs.getDouble("total"));
                purchase.setCreated(rs.getString("created"));
                list.add(purchase);
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar las compras", e);
        }
        return list;
    }

    //Detalle de una compra para imprimir la factura
    public List<Purchases> listPurchaseDetailQuery(int id) {
        List<Purchases> list = new ArrayList<>();
        String query = "SELECT pu.created, pude.purchase_price, pude.purchase_amount, pude.purchase_subtotal, "
                + "su.name AS supplier_name, pro.name AS product_name, em.full_name "
                + "FROM purchases pu "
                + "INNER JOIN purchase_details pude ON pu.id = pude.purchase_id "
                + "INNER JOIN products pro ON pude.product_id = pro.id "
                + "INNER JOIN suppliers su ON pu.supplier_id = su.id "
                + "INNER JOIN employees em ON pu.employee_id = em.id WHERE pu.id = ?";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query)) {
            pst.setInt(1, id);
            try (ResultSet rs = pst.executeQuery()) {
                while (rs.next()) {
                    Purchases purchase = new Purchases();
                    purchase.setProduct_name(rs.getString("product_name"));
                    purchase.setPurchase_amount(rs.getInt("purchase_amount"));
                    purchase.setPurchase_price(rs.getDouble("purchase_price"));
                    purchase.setPurchase_subtotal(rs.getDouble("purchase_subtotal"));
                    purchase.setSupplier_name_product(rs.getString("supplier_name"));
                    purchase.setCreated(rs.getString("created"));
                    purchase.setPurchase(rs.getString("full_name"));
                    list.add(purchase);
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar el detalle de la compra", e);
        }
        return list;
    }

    /** Datos completos de una compra para imprimir su comprobante. */
    public Receipt getReceipt(int purchaseId) {
        Receipt receipt = new Receipt();
        receipt.setType(Receipt.Type.PURCHASE);
        String header = "SELECT pu.id, DATE_FORMAT(pu.created, '%d/%m/%Y %H:%i:%s') AS created, su.id AS supplier_id, su.name AS supplier, "
                + "em.full_name AS employee FROM purchases pu "
                + "INNER JOIN suppliers su ON pu.supplier_id = su.id "
                + "INNER JOIN employees em ON pu.employee_id = em.id WHERE pu.id = ?";
        String details = "SELECT d.product_id, p.name, d.purchase_amount, d.purchase_price FROM purchase_details d "
                + "INNER JOIN products p ON d.product_id = p.id WHERE d.purchase_id = ? ORDER BY d.id";
        try (Connection conn = cn.getConnection()) {
            try (PreparedStatement pst = conn.prepareStatement(header)) {
                pst.setInt(1, purchaseId);
                try (ResultSet rs = pst.executeQuery()) {
                    if (!rs.next()) {
                        return receipt;
                    }
                    receipt.setFolio(rs.getInt("id"));
                    receipt.setDate(rs.getString("created"));
                    receipt.setPartyId(rs.getString("supplier_id"));
                    receipt.setPartyName(rs.getString("supplier"));
                    receipt.setEmployee(rs.getString("employee"));
                }
            }
            try (PreparedStatement pst = conn.prepareStatement(details)) {
                pst.setInt(1, purchaseId);
                try (ResultSet rs = pst.executeQuery()) {
                    while (rs.next()) {
                        receipt.getItems().add(new LineItem(rs.getInt("product_id"), rs.getString("name"),
                                rs.getInt("purchase_amount"), rs.getBigDecimal("purchase_price")));
                    }
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar el comprobante de compra", e);
        }
        return receipt;
    }
}
