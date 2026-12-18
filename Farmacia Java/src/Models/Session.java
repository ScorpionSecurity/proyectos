package Models;

/**
 * Datos del empleado que inicio sesion. Sustituye a las antiguas variables
 * estaticas de EmployeesDao.
 */
public final class Session {

    public static final String ROLE_ADMIN = "Administrador";
    public static final String ROLE_AUX = "Auxiliar";

    private static Employees current;

    private Session() {
    }

    public static void start(Employees employee) {
        current = employee;
    }

    public static void clear() {
        current = null;
    }

    public static boolean isActive() {
        return current != null;
    }

    public static Employees getEmployee() {
        return current;
    }

    public static int getId() {
        return current == null ? 0 : current.getId();
    }

    public static String getFullName() {
        return current == null || current.getFull_name() == null ? "" : current.getFull_name();
    }

    public static String getUsername() {
        return current == null || current.getUsername() == null ? "" : current.getUsername();
    }

    public static String getRol() {
        return current == null || current.getRol() == null ? "" : current.getRol();
    }

    public static boolean isAdmin() {
        return ROLE_ADMIN.equalsIgnoreCase(getRol().trim());
    }
}
