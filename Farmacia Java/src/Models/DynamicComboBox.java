package Models;

/**
 * Elemento para JComboBox que guarda id y nombre; muestra el nombre.
 * equals/hashCode comparan por id para que setSelectedItem funcione.
 */
public class DynamicComboBox {

    private int id;
    private String name;

    public DynamicComboBox(int id, String name) {
        this.id = id;
        this.name = name;
    }

    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    @Override
    public boolean equals(Object o) {
        return o instanceof DynamicComboBox && ((DynamicComboBox) o).id == this.id;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(id);
    }

    @Override
    public String toString() {
        return this.getName();
    }
}
