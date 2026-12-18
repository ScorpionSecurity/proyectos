package Controllers;

import Models.Categories;
import Models.CategoriesDao;
import Models.DynamicComboBox;
import Models.Session;
import Utils.Dialogs;
import Utils.TableUtil;
import Utils.Validator;
import Views.SystemView;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.util.List;
import javax.swing.table.DefaultTableModel;
import org.jdesktop.swingx.autocomplete.AutoCompleteDecorator;

public class CategoriesController extends MouseAdapter implements ActionListener, KeyListener {

    private static final int TAB_INDEX = 6;

    private final Categories category;
    private final CategoriesDao categoryDao;
    private final SystemView views;

    public CategoriesController(Categories category, CategoriesDao categoryDao, SystemView views) {
        this.category = category;
        this.categoryDao = categoryDao;
        this.views = views;
        this.views.btn_register_category.addActionListener(this);
        this.views.txt_search_category.addKeyListener(this);
        this.views.btn_update_category.addActionListener(this);
        this.views.categories_table.addMouseListener(this);
        this.views.btn_delete_category.addActionListener(this);
        this.views.btn_cancel_category.addActionListener(this);
        this.views.jLabelCategories.addMouseListener(this);
        getCategoryName();
        AutoCompleteDecorator.decorate(views.cmb_product_category);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if (!Session.isAdmin()) {
            return;
        }
        if (e.getSource() == views.btn_register_category) {
            String name = Validator.text(views.txt_category_name);
            if (name.isEmpty()) {
                Dialogs.warning("El nombre de la categoria es obligatorio.");
                return;
            }
            category.setName(name);
            if (categoryDao.registerCategoryQuery(category)) {
                refresh();
                Dialogs.info("Categoria registrada con exito.");
            }
        } else if (e.getSource() == views.btn_update_category) {
            Integer id = Validator.positiveInt(views.txt_category_id.getText());
            String name = Validator.text(views.txt_category_name);
            if (id == null) {
                Dialogs.warning("Seleccione una categoria de la tabla para modificarla.");
                return;
            }
            if (name.isEmpty()) {
                Dialogs.warning("El nombre de la categoria es obligatorio.");
                return;
            }
            category.setId(id);
            category.setName(name);
            if (categoryDao.updateCategoryQuery(category)) {
                refresh();
                Dialogs.info("Categoria modificada con exito.");
            }
        } else if (e.getSource() == views.btn_delete_category) {
            int row = views.categories_table.getSelectedRow();
            if (row == -1) {
                Dialogs.warning("Seleccione la categoria que desea eliminar.");
                return;
            }
            int id = Integer.parseInt(views.categories_table.getValueAt(row, 0).toString());
            String name = String.valueOf(views.categories_table.getValueAt(row, 1));
            if (Dialogs.confirm("¿Eliminar la categoria \"" + name + "\"?")
                    && categoryDao.deleteCategoriesQuery(id)) {
                refresh();
                Dialogs.info("Categoria eliminada con exito.");
            }
        } else if (e.getSource() == views.btn_cancel_category) {
            cleanFields();
        }
    }

    private void refresh() {
        cleanFields();
        listAllCategories();
        getCategoryName();
    }

    public void cleanFields() {
        views.txt_category_id.setText("");
        views.txt_category_name.setText("");
        views.btn_register_category.setEnabled(true);
        views.categories_table.clearSelection();
    }

    @Override
    public void keyTyped(KeyEvent e) {
    }

    @Override
    public void keyPressed(KeyEvent e) {
    }

    @Override
    public void keyReleased(KeyEvent e) {
        if (e.getSource() == views.txt_search_category) {
            listAllCategories();
        }
    }

    public void cleanTable() {
        TableUtil.clear(views.categories_table);
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.categories_table) {
            int row = views.categories_table.rowAtPoint(e.getPoint());
            if (row < 0) {
                return;
            }
            views.txt_category_id.setText(views.categories_table.getValueAt(row, 0).toString());
            views.txt_category_name.setText(views.categories_table.getValueAt(row, 1).toString());
            views.btn_register_category.setEnabled(false);
        } else if (e.getSource() == views.jLabelCategories) {
            if (Session.isAdmin()) {
                views.jTabbedPane1.setSelectedIndex(TAB_INDEX);
                cleanFields();
                listAllCategories();
            } else {
                views.jTabbedPane1.setEnabledAt(TAB_INDEX, false);
                views.jLabelCategories.setEnabled(false);
                Dialogs.warning("Solo un Administrador puede gestionar categorias.");
            }
        }
    }

    public void listAllCategories() {
        DefaultTableModel model = TableUtil.clear(views.categories_table);
        if (!Session.isAdmin()) {
            return;
        }
        List<Categories> list = categoryDao.listCategoriesQuery(views.txt_search_category.getText());
        for (Categories c : list) {
            model.addRow(new Object[]{c.getId(), c.getName()});
        }
    }

    /** Llena el combo de categorias del modulo Productos. */
    public void getCategoryName() {
        Object selected = views.cmb_product_category.getSelectedItem();
        views.cmb_product_category.removeAllItems();
        for (Categories c : categoryDao.listCategoriesQuery("")) {
            views.cmb_product_category.addItem(new DynamicComboBox(c.getId(), c.getName()));
        }
        if (selected != null) {
            views.cmb_product_category.setSelectedItem(selected);
        }
    }
}
