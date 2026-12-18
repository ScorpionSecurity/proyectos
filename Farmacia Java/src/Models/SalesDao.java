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

public class SalesDao {

    private final ConnectionMySQL cn = new ConnectionMySQL();

    /**
     * Registra una venta completa en una sola transaccion: cabecera, detalles y
     * descuento de inventario. Si cualquier paso falla (p. ej. no hay stock
     * suficiente) no se guarda nada.
     *
     * @return numero de factura generado
     */
    public int registerSale(int customerId, int employeeId, List<LineItem> items, Payment payment)
            throws SQLException, BusinessException {
        if (items == null || items.isEmpty()) {
            throw new BusinessException("La venta no tiene productos.");
        }
        BigDecimal total = BigDecimal.ZERO;
        for (LineItem item : items) {
            total = total.add(item.getSubtotal());
        }
        String insertSale = "INSERT INTO sales (customer_id, employee_id, total, sale_date, payment_method, "
                + "amount_paid, change_given) VALUES (?,?,?,?,?,?,?)";
        String insertDetail = "INSERT INTO sale_details (product_id, sale_id, sale_quantity, sale_price, "
                + "sale_subtotal) VALUES (?,?,?,?,?)";
        String discountStock = "UPDATE products SET product_quantity = product_quantity - ?, updated = ? "
                + "WHERE id = ? AND product_quantity >= ?";

        try (Connection conn = cn.getConnection()) {
            conn.setAutoCommit(false);
            try {
                Timestamp now = new Timestamp(System.currentTimeMillis());
                int saleId;
                try (PreparedStatement pst = conn.prepareStatement(insertSale, Statement.RETURN_GENERATED_KEYS)) {
                    pst.setInt(1, customerId);
                    pst.setInt(2, employeeId);
                    pst.setBigDecimal(3, total);
                    pst.setTimestamp(4, now);
                    pst.setString(5, payment.getMethod());
                    pst.setBigDecimal(6, payment.getAmountPaid());
                    pst.setBigDecimal(7, payment.getChange());
                    pst.executeUpdate();
                    try (ResultSet keys = pst.getGeneratedKeys()) {
                        if (!keys.next()) {
                            throw new SQLException("No se obtuvo el numero de venta generado");
                        }
                        saleId = keys.getInt(1);
                    }
                }
                try (PreparedStatement detail = conn.prepareStatement(insertDetail);
                     PreparedStatement stock = conn.prepareStatement(discountStock)) {
                    for (LineItem item : items) {
                        stock.setInt(1, item.getQuantity());
                        stock.setTimestamp(2, now);
                        stock.setInt(3, item.getProductId());
                        stock.setInt(4, item.getQuantity());
                        if (stock.executeUpdate() == 0) {
                            throw new BusinessException("Stock insuficiente para \"" + item.getProductName()
                                    + "\". Actualice la venta e intente de nuevo.");
                        }
                        detail.setInt(1, item.getProductId());
                        detail.setInt(2, saleId);
                        detail.setInt(3, item.getQuantity());
                        detail.setBigDecimal(4, item.getPrice());
                        detail.setBigDecimal(5, item.getSubtotal());
                        detail.addBatch();
                    }
                    detail.executeBatch();
                }
                conn.commit();
                return saleId;
            } catch (SQLException | BusinessException | RuntimeException e) {
                conn.rollback();
                throw e;
            }
        }
    }

    //Listar todas las ventas (reporte)
    public List<Sales> listAllSalesQuery() {
        List<Sales> list = new ArrayList<>();
        String query = "SELECT s.id AS invoice, c.full_name AS customer, e.full_name AS employee, "
                + "s.total, DATE_FORMAT(s.sale_date, '%d/%m/%Y %H:%i') AS sale_date FROM sales s "
                + "INNER JOIN customers c ON s.customer_id = c.id "
                + "INNER JOIN employees e ON s.employee_id = e.id ORDER BY s.id DESC";
        try (Connection conn = cn.getConnection();
             PreparedStatement pst = conn.prepareStatement(query);
             ResultSet rs = pst.executeQuery()) {
            while (rs.next()) {
                Sales sale = new Sales();
                sale.setId(rs.getInt("invoice"));
                sale.setCustomer_name(rs.getString("customer"));
                sale.setEmployee_name(rs.getString("employee"));
                sale.setTotal_to_pay(rs.getDouble("total"));
                sale.setSale_date(rs.getString("sale_date"));
                list.add(sale);
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar las ventas", e);
        }
        return list;
    }

    /** Datos completos de una venta para imprimir o reimprimir su ticket. */
    public Receipt getReceipt(int saleId) {
        Receipt receipt = new Receipt();
        receipt.setType(Receipt.Type.SALE);
        String header = "SELECT s.id, DATE_FORMAT(s.sale_date, '%d/%m/%Y %H:%i:%s') AS sale_date, s.payment_method, s.amount_paid, s.change_given, "
                + "c.id AS customer_id, c.full_name AS customer, e.full_name AS employee FROM sales s "
                + "INNER JOIN customers c ON s.customer_id = c.id "
                + "INNER JOIN employees e ON s.employee_id = e.id WHERE s.id = ?";
        String details = "SELECT d.product_id, p.name, d.sale_quantity, d.sale_price FROM sale_details d "
                + "INNER JOIN products p ON d.product_id = p.id WHERE d.sale_id = ? ORDER BY d.id";
        try (Connection conn = cn.getConnection()) {
            try (PreparedStatement pst = conn.prepareStatement(header)) {
                pst.setInt(1, saleId);
                try (ResultSet rs = pst.executeQuery()) {
                    if (!rs.next()) {
                        return receipt;
                    }
                    receipt.setFolio(rs.getInt("id"));
                    receipt.setDate(rs.getString("sale_date"));
                    receipt.setPaymentMethod(rs.getString("payment_method"));
                    receipt.setAmountPaid(rs.getBigDecimal("amount_paid"));
                    receipt.setChange(rs.getBigDecimal("change_given"));
                    receipt.setPartyId(rs.getString("customer_id"));
                    receipt.setPartyName(rs.getString("customer"));
                    receipt.setEmployee(rs.getString("employee"));
                }
            }
            try (PreparedStatement pst = conn.prepareStatement(details)) {
                pst.setInt(1, saleId);
                try (ResultSet rs = pst.executeQuery()) {
                    while (rs.next()) {
                        receipt.getItems().add(new LineItem(rs.getInt("product_id"), rs.getString("name"),
                                rs.getInt("sale_quantity"), rs.getBigDecimal("sale_price")));
                    }
                }
            }
        } catch (SQLException e) {
            Dialogs.dbError("consultar el ticket de venta", e);
        }
        return receipt;
    }
}
