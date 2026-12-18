package Utils;

import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.math.BigDecimal;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.Properties;

/**
 * Datos del negocio que se imprimen en tickets y comprobantes.
 * Se leen de {@code negocio.properties} (carpeta de ejecucion o classpath).
 */
public final class StoreConfig {

    private static final String FILE = "negocio.properties";
    private static Properties props;

    private StoreConfig() {
    }

    private static synchronized Properties get() {
        if (props != null) {
            return props;
        }
        Properties p = new Properties();
        Path external = Paths.get(FILE);
        try {
            if (Files.exists(external)) {
                try (InputStreamReader in = new InputStreamReader(new FileInputStream(external.toFile()),
                        StandardCharsets.UTF_8)) {
                    p.load(in);
                }
            } else {
                try (InputStream in = StoreConfig.class.getResourceAsStream("/" + FILE)) {
                    if (in != null) {
                        p.load(new InputStreamReader(in, StandardCharsets.UTF_8));
                    }
                }
            }
        } catch (IOException e) {
            System.err.println("No se pudo leer " + FILE + ": " + e.getMessage());
        }
        props = p;
        return props;
    }

    private static String value(String key, String def) {
        String v = get().getProperty(key);
        return v == null || v.trim().isEmpty() ? def : v.trim();
    }

    public static String name() {
        return value("negocio.nombre", "Farmacia Scorpion Security");
    }

    public static String address() {
        return value("negocio.direccion", "San Juan del Rio, Queretaro");
    }

    public static String phone() {
        return value("negocio.telefono", "");
    }

    public static String rfc() {
        return value("negocio.rfc", "");
    }

    public static String footer() {
        return value("ticket.mensaje", "Gracias por su compra");
    }

    /** Tasa de IVA en porcentaje (0 = no se desglosa; los medicamentos suelen ser tasa 0%). */
    public static BigDecimal ivaRate() {
        try {
            return new BigDecimal(value("ticket.iva_porcentaje", "0"));
        } catch (NumberFormatException e) {
            return BigDecimal.ZERO;
        }
    }

    /** Ancho del papel del ticket en milimetros (58 u 80). */
    public static int paperWidthMm() {
        try {
            int mm = Integer.parseInt(value("ticket.ancho_mm", "80"));
            return mm < 48 ? 58 : Math.min(mm, 216);
        } catch (NumberFormatException e) {
            return 80;
        }
    }

    /** Existencia a partir de la cual un producto se marca como "stock bajo". */
    public static int minStock() {
        try {
            return Math.max(0, Integer.parseInt(value("inventario.stock_minimo", "10")));
        } catch (NumberFormatException e) {
            return 10;
        }
    }
}
