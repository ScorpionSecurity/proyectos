package Models;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;

/**
 * Datos de un ticket de venta o comprobante de compra listos para imprimir.
 */
public class Receipt {

    public enum Type { SALE, PURCHASE }

    private Type type;
    private int folio;
    private String date;
    private String employee;
    private String partyId;
    private String partyName;
    private String paymentMethod;
    private BigDecimal amountPaid;
    private BigDecimal change;
    private final List<LineItem> items = new ArrayList<>();

    public Type getType() { return type; }
    public void setType(Type type) { this.type = type; }
    public int getFolio() { return folio; }
    public void setFolio(int folio) { this.folio = folio; }
    public String getDate() { return date; }
    public void setDate(String date) { this.date = date; }
    public String getEmployee() { return employee; }
    public void setEmployee(String employee) { this.employee = employee; }
    public String getPartyId() { return partyId; }
    public void setPartyId(String partyId) { this.partyId = partyId; }
    public String getPartyName() { return partyName; }
    public void setPartyName(String partyName) { this.partyName = partyName; }
    public String getPaymentMethod() { return paymentMethod; }
    public void setPaymentMethod(String paymentMethod) { this.paymentMethod = paymentMethod; }
    public BigDecimal getAmountPaid() { return amountPaid; }
    public void setAmountPaid(BigDecimal amountPaid) { this.amountPaid = amountPaid; }
    public BigDecimal getChange() { return change; }
    public void setChange(BigDecimal change) { this.change = change; }
    public List<LineItem> getItems() { return items; }

    public BigDecimal getTotal() {
        BigDecimal total = BigDecimal.ZERO;
        for (LineItem i : items) {
            total = total.add(i.getSubtotal());
        }
        return total;
    }

    public int getTotalUnits() {
        int n = 0;
        for (LineItem i : items) {
            n += i.getQuantity();
        }
        return n;
    }

    public boolean isEmpty() {
        return items.isEmpty();
    }
}
