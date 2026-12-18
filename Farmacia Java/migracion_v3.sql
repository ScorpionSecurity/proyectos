-- =====================================================================
--  Sistema Farmacia - Migracion a la version 3 (tickets de venta)
--  Base de datos: pharmacy_database (MySQL 8.0.16 o superior)
--
--  Requisito: haber aplicado antes migracion_v2.sql (o haber importado
--  el Dump20250603.sql de la version 2 o 3).
--
--  Agrega a la tabla sales la forma de pago, el importe recibido y el
--  cambio entregado, que se imprimen en el ticket. Conserva todos los
--  datos. Puede ejecutarse mas de una vez sin causar errores.
--
--  Uso:  mysql -u root -p < migracion_v3.sql
--  (si su usuario root no tiene contraseña:  mysql -u root < migracion_v3.sql)
-- =====================================================================

USE `pharmacy_database`;

DELIMITER $$
DROP PROCEDURE IF EXISTS `_mig_add_column`$$
CREATE PROCEDURE `_mig_add_column`(IN p_table VARCHAR(64), IN p_column VARCHAR(64), IN p_definition VARCHAR(255))
BEGIN
  IF NOT EXISTS (SELECT 1 FROM information_schema.COLUMNS
                 WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = p_table AND COLUMN_NAME = p_column) THEN
    SET @s = CONCAT('ALTER TABLE `', p_table, '` ADD COLUMN `', p_column, '` ', p_definition);
    PREPARE st FROM @s; EXECUTE st; DEALLOCATE PREPARE st;
  END IF;
END$$
DELIMITER ;

CALL `_mig_add_column`('sales', 'payment_method',
     'VARCHAR(20) NOT NULL DEFAULT ''Efectivo'' AFTER `total`');
CALL `_mig_add_column`('sales', 'amount_paid',
     'DECIMAL(12,2) DEFAULT NULL COMMENT ''Importe recibido del cliente'' AFTER `payment_method`');
CALL `_mig_add_column`('sales', 'change_given',
     'DECIMAL(12,2) DEFAULT NULL COMMENT ''Cambio entregado'' AFTER `amount_paid`');

DROP PROCEDURE IF EXISTS `_mig_add_column`;

SELECT 'Migracion v3 completada' AS resultado;
