package Main;

import Views.LoginView;
import javax.swing.SwingUtilities;
import javax.swing.UIManager;

/**
 * Punto de entrada del sistema Farmacia.
 */
public class main {

    public static void main(String[] args) {
        try {
            for (UIManager.LookAndFeelInfo info : UIManager.getInstalledLookAndFeels()) {
                if ("Nimbus".equals(info.getName())) {
                    UIManager.setLookAndFeel(info.getClassName());
                    break;
                }
            }
        } catch (Exception e) {
            // Si Nimbus no esta disponible se usa el aspecto por defecto
        }
        SwingUtilities.invokeLater(() -> new LoginView().setVisible(true));
    }
}
