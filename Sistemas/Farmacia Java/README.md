# Farmacia Java · Punto de venta para farmacia

Sistema de escritorio para administrar una farmacia: ventas con cobro y **ticket**, compras a proveedores, inventario, clientes, empleados con roles y reportes. Desarrollado en **Java Swing (NetBeans)** con base de datos **MySQL**.

<img alt="Java: 22+" src="https://img.shields.io/badge/Java-22%2B-ED8B00?style=flat-square&logo=openjdk&logoColor=white"> <img alt="MySQL: 8" src="https://img.shields.io/badge/MySQL-8-4479A1?style=flat-square&logo=mysql&logoColor=white"> <img alt="NetBeans: Ant" src="https://img.shields.io/badge/NetBeans-Ant-1B6AC6?style=flat-square&logo=apachenetbeanside&logoColor=white"> <img alt="Plataforma: Escritorio" src="https://img.shields.io/badge/Plataforma-Escritorio-555555?style=flat-square">

**Contenido:** [Capturas](#capturas) · [Funciones](#funciones) · [Requisitos](#requisitos) · [Instalación](#instalación) · [Estructura](#estructura) · [Contacto](#scorpion-security)

## Capturas

<p align="center">
<img src="docs/capturas/cobro.png" alt="Pantalla de cobro" height="320"> <img src="docs/capturas/ticket.png" alt="Ticket de venta" height="320">
</p>

## Funciones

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

## Requisitos

- JDK 22 o superior (el proyecto compila con `javac.source=22`)
- Apache NetBeans (proyecto Ant)
- MySQL 8 (o MariaDB compatible) — por ejemplo con XAMPP o MySQL Workbench
- Librerías incluidas en `Conector/`: MySQL Connector/J 9.0.0 y SwingX 1.6.4

## Instalación

1. **Base de datos:** importa `Dump20250603.sql` en MySQL (crea `pharmacy_database` con datos de ejemplo).
   Si ya tenías una base anterior, ejecuta `migracion_v3.sql` en su lugar.
2. **Conexión:** edita `db.properties` con tu usuario y contraseña de MySQL (si tu MySQL local no tiene contraseña, deja `db.password=` vacío).
3. **Datos del negocio:** edita `negocio.properties` para que aparezcan en el ticket.
4. Abre la carpeta en NetBeans → *Clean and Build* → *Run*.

**Usuarios de ejemplo:** `Marco`, `Katia` (Administrador) y `Colon` (Auxiliar), contraseña `1234`. Cámbialas al instalar en un negocio real.

## Estructura

```
src/
├── Controllers/   Lógica de cada módulo
├── Models/        Acceso a datos (DAO), sesión, seguridad
├── Views/         Pantallas Swing (.form editables en NetBeans), cobro y ticket
├── Utils/         Dinero, validación, tablas, configuración, número a letra
└── Images/        Íconos
```

> Las cuentas y los datos incluidos son de ejemplo. Cambia las contraseñas antes de usar el sistema en un negocio real.

## Scorpion Security

Desarrollamos sistemas a la medida, apps Android, proyectos IoT e inteligencia artificial, y damos soporte técnico, cursos y asesorías. San Juan del Río, Querétaro (Zona Oriente).

**¿Quieres este sistema en tu negocio, o uno personalizado?** Escríbenos y lo cotizamos.

[WhatsApp](https://wa.me/524271221183) · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)

Más proyectos en [github.com/ScorpionSecurity](https://github.com/ScorpionSecurity).

---

<sub>© Scorpion Security, Marco Sánchez. El código se comparte como muestra de portafolio.</sub>
