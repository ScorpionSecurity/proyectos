package Controllers;

import Models.Employees;
import Models.Session;
import Views.SystemView;
import java.awt.Color;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;

public class SettingsControllers implements MouseListener{
    private SystemView views;
    public SettingsControllers (SystemView views){
        this.views = views;
        
        this.views.jLabelProducts.addMouseListener(this);
        this.views.jLabelPurchases.addMouseListener(this);
        this.views.jLabelCustomers.addMouseListener(this);
        this.views.jLabelEmployees.addMouseListener(this);
        this.views.jLabelSuppliers.addMouseListener(this);
        this.views.jLabelCategories.addMouseListener(this);
        this.views.jLabelReports.addMouseListener(this);
        this.views.jLabelSettings.addMouseListener(this);
        
        this.views.jLabelSales.addMouseListener(this);
        
        Profile();
        
        
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        if (e.getSource() == views.jLabelSettings) {
            Profile();
            views.txt_password_modify.setText("");
            views.txt_password_midify_confirm.setText("");
            views.jTabbedPane1.setSelectedIndex(8);
        }
    }

    @Override
    public void mousePressed(MouseEvent e) {
        
    }

    @Override
    public void mouseReleased(MouseEvent e) {
       
    }

    @Override
    public void mouseEntered(MouseEvent e) {
        if(e.getSource() == views.jLabelProducts){
            views.jPanelProducts.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelPurchases){
             views.jPanelPurchases.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelCustomers){
             views.jPanelCustomers.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelEmployees){
             views.jPanelEmployees.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelSuppliers){
             views.jPanelSuppliers.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelCategories){
             views.jPanelCategories.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelReports){
             views.jPanelReports.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelSettings){
             views.jPanelSetting.setBackground(new Color(152,202,63));
        }
        else if(e.getSource() == views.jLabelSales){
             views.jPanelSales.setBackground(new Color(152,202,63));
        }
    }

    @Override
    public void mouseExited(MouseEvent e) {
        if(e.getSource() == views.jLabelProducts){
            views.jPanelProducts.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelPurchases){
             views.jPanelPurchases.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelCustomers){
             views.jPanelCustomers.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelEmployees){
             views.jPanelEmployees.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelSuppliers){
             views.jPanelSuppliers.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelCategories){
             views.jPanelCategories.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelReports){
             views.jPanelReports.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelSettings){
             views.jPanelSetting.setBackground(new Color(18,45,61));
        }
        else if(e.getSource() == views.jLabelSales){
             views.jPanelSales.setBackground(new Color(18,45,61));
        }
        
    }

    private void Profile() {
        Employees e = Session.getEmployee();
        if (e == null) {
            return;
        }
        this.views.txt_id_profile.setText(String.valueOf(e.getId()));
        this.views.txt_name_profile.setText(e.getFull_name());
        this.views.txt_address_profile.setText(e.getAddress());
        this.views.txt_phone_profile.setText(e.getTelephone());
        this.views.txt_email_profile.setText(e.getEmail());
    }
}
