# 💊 Sistema Farmacia — Punto de venta en Java + MySQL

Sistema de escritorio para administrar una farmacia: ventas con cobro y **ticket**, compras a proveedores, inventario, clientes, empleados con roles y reportes. Desarrollado en **Java Swing (NetBeans)** con base de datos **MySQL**.

> Desarrollado por **Scorpion Security** — San Juan del Río, Querétaro.
> ¿Quieres un sistema así para tu negocio? Lo adaptamos a tu medida. 👉 [Contáctanos](#-scorpion-security--trabajos-a-la-medida)

<p align="center">
  <img src="docs/capturas/cobro.png" alt="Pantalla de cobro" height="320">
  &nbsp;&nbsp;
  <img src="docs/capturas/ticket.png" alt="Ticket de venta" height="320">
</p>

---

## ✨ Funciones

| Módulo | Qué hace |
|---|---|
| **Ventas** | Búsqueda de producto por código, carrito, validación de existencias, cobro en efectivo/tarjeta/transferencia con cálculo de cambio. |
| **Ticket** | Ticket para impresora térmica de 58 u 80 mm (o PDF), importe con letra, reimpresión de ventas anteriores. |
| **Compras** | Registro de compras a proveedores con actualización automática del inventario y comprobante. |
| **Productos** | Alta, edición y búsqueda; aviso de stock bajo. |
| **Clientes / Proveedores / Categorías** | Catálogos completos con validación de datos. |
| **Empleados** | Roles *Administrador* y *Auxiliar*; contraseñas cifradas con PBKDF2. |
| **Reportes** | Historial de ventas y compras con detalle. |
| **Configuración** | Datos del negocio en `negocio.properties` (nombre, dirección, RFC, mensaje del ticket, ancho de papel, IVA) sin recompilar. |

**Mejoras técnicas:** consultas con `PreparedStatement` (sin inyección SQL), transacciones en ventas y compras, descuento de existencias atómico, manejo de dinero con `BigDecimal`, cierre correcto de conexiones y diseño editable de forma visual desde el diseñador de NetBeans.

## 🧰 Requisitos

- JDK 22 o superior (el proyecto compila con `javac.source=22`)
- Apache NetBeans (proyecto Ant)
- MySQL 8 (o MariaDB compatible) — por ejemplo con XAMPP o MySQL Workbench
- Librerías incluidas en `Conector/`: MySQL Connector/J 9.0.0 y SwingX 1.6.4

## 🚀 Instalación

1. **Base de datos:** importa `Dump20250603.sql` en MySQL (crea `pharmacy_database` con datos de ejemplo).
   Si ya tenías una base anterior, ejecuta `migracion_v3.sql` en su lugar.
2. **Conexión:** edita `db.properties` con tu usuario y contraseña de MySQL (si tu MySQL local no tiene contraseña, deja `db.password=` vacío).
3. **Datos del negocio:** edita `negocio.properties` para que aparezcan en el ticket.
4. Abre la carpeta en NetBeans → *Clean and Build* → *Run*.

**Usuarios de ejemplo:** `Marco`, `Katia` (Administrador) y `Colon` (Auxiliar), contraseña `1234`. Cámbialas al instalar en un negocio real.

## 📁 Estructura

```
src/
├── Controllers/   Lógica de cada módulo
├── Models/        Acceso a datos (DAO), sesión, seguridad
├── Views/         Pantallas Swing (.form editables en NetBeans), cobro y ticket
├── Utils/         Dinero, validación, tablas, configuración, número a letra
└── Images/        Íconos
```

---

## 🦂 Scorpion Security — Trabajos a la medida

En **Scorpion Security** desarrollamos soluciones tecnológicas para negocios, escuelas y emprendedores:

- 💻 **Sistemas a la medida**: punto de venta para tiendas, farmacias, gimnasios, control de inventario, cobranza y más (Java, Python, bases de datos MySQL).
- 📱 **Aplicaciones Android** para tu negocio.
- 🌐 **Proyectos IoT** con ESP32 y Arduino: monitoreo, sensores, domótica y Home Assistant.
- 🤖 **Inteligencia artificial y visión por computadora** (YOLO, OpenCV, TinyML).
- 🛠️ **Soporte técnico** a computadoras y laptops: mantenimiento, formateo, instalación de software.
- 🎓 **Cursos y asesorías** de programación, IoT, IA y proyectos escolares/universitarios.

📍 San Juan del Río, Querétaro (Zona Oriente)
▶️ YouTube: [@AprendamosconScorpionSecurity](https://www.youtube.com/@AprendamosconScorpionSecurity)
🎵 TikTok / Instagram: **@scorpionmarcosanchez**

**¿Te interesa este sistema o uno personalizado? Escríbenos por cualquiera de nuestras redes y cotizamos tu proyecto.**

---

<sub>© Scorpion Security — Marco Sánchez. El código se comparte como muestra de portafolio.</sub>
