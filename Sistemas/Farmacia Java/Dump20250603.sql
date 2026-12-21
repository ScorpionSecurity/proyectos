-- =====================================================================
--  Sistema Farmacia - Respaldo completo de la base de datos (version 3)
--  Base de datos: pharmacy_database  |  MySQL 8.0.16 o superior
--
--  Contiene la estructura nueva (importes DECIMAL, reglas de integridad, forma de pago del ticket,
--  usuario unico, contraseñas cifradas) y los datos del respaldo
--  original del 03/06/2025.
--
--  ATENCION: al importarlo se REEMPLAZAN las tablas existentes de
--  pharmacy_database (DROP TABLE IF EXISTS). Si su base actual tiene
--  datos que no estan en este archivo, ejecute en su lugar migracion_v2.sql
--  y despues migracion_v3.sql.
--
--  Usuarios de prueba (contraseña 1234 para los tres):
--    Marco (Administrador) - Katia (Administrador) - Colon (Auxiliar)
--  Cambie esas contraseñas en Configuraciones > Perfil al entrar.
--
--  Importar:  mysql -u root -p < Dump20250603.sql
--  o en MySQL Workbench: Server > Data Import > Import from Self-Contained File
-- =====================================================================

-- MySQL dump 10.13  Distrib 8.0.46, for Linux (x86_64)
--
-- Host: localhost    Database: pharmacy_database
-- ------------------------------------------------------
-- Server version	8.0.46-0ubuntu0.24.04.6

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!50503 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `pharmacy_database`
--

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `pharmacy_database` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci */ /*!80016 DEFAULT ENCRYPTION='N' */;

USE `pharmacy_database`;

--
-- Table structure for table `categories`
--

DROP TABLE IF EXISTS `categories`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `categories` (
  `id` int NOT NULL AUTO_INCREMENT,
  `name` varchar(60) NOT NULL,
  `created` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uq_categories_name` (`name`)
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `categories`
--

LOCK TABLES `categories` WRITE;
/*!40000 ALTER TABLE `categories` DISABLE KEYS */;
INSERT INTO `categories` VALUES (1,'Natural Medicamento','2024-10-02 17:18:21','2024-10-02 18:03:14');
INSERT INTO `categories` VALUES (2,'Tomado','2024-10-02 17:33:52','2024-10-02 17:46:21');
INSERT INTO `categories` VALUES (3,'Pastillas','2024-10-02 17:44:50','2024-10-02 17:44:50');
/*!40000 ALTER TABLE `categories` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `customers`
--

DROP TABLE IF EXISTS `customers`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `customers` (
  `id` int NOT NULL,
  `full_name` varchar(60) NOT NULL,
  `address` varchar(60) DEFAULT NULL,
  `telephone` varchar(20) DEFAULT NULL,
  `email` varchar(255) DEFAULT NULL,
  `created` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `customers`
--

LOCK TABLES `customers` WRITE;
/*!40000 ALTER TABLE `customers` DISABLE KEYS */;
INSERT INTO `customers` VALUES (201,'Katherine Morales','San Juan del Rio','9834567845','Katherine@gmail.com','2024-10-02 11:24:19','2024-10-02 11:24:19');
INSERT INTO `customers` VALUES (202,'Pao Belen','Las Palomas','0001112223','Pao@gmail.com','2024-10-02 11:56:31','2024-10-02 11:56:31');
INSERT INTO `customers` VALUES (203,'Ilse Godinez','Pedregoso Infonavid','123456789','IlseG@gmail.com','2024-10-02 11:57:46','2024-10-02 12:18:16');
INSERT INTO `customers` VALUES (204,'Andrea Barron','3ra Seccion','000000000','Andrea@gmail.com','2024-10-02 12:13:21','2024-10-02 12:13:21');
/*!40000 ALTER TABLE `customers` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `employees`
--

DROP TABLE IF EXISTS `employees`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `employees` (
  `id` int NOT NULL,
  `full_name` varchar(60) NOT NULL,
  `username` varchar(60) NOT NULL,
  `address` varchar(60) DEFAULT NULL,
  `telephone` varchar(20) DEFAULT NULL,
  `email` varchar(255) DEFAULT NULL,
  `password` varchar(255) NOT NULL COMMENT 'Hash PBKDF2 (pbkdf2$iteraciones$sal$hash)',
  `rol` varchar(20) NOT NULL DEFAULT 'Auxiliar',
  `created` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uq_employees_username` (`username`),
  CONSTRAINT `chk_employees_rol` CHECK ((`rol` in (_utf8mb4'Administrador',_utf8mb4'Auxiliar')))
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `employees`
--

LOCK TABLES `employees` WRITE;
/*!40000 ALTER TABLE `employees` DISABLE KEYS */;
INSERT INTO `employees` VALUES (1,'Cristobal Colon','Colon','SJR Qro','4271220000','Cristobal@gmail.com','pbkdf2$120000$wkc4gZujFYYHjLkXMRHcNQ==$fOLpbeQdGPPwAfrV6YMNN/BEiZVZMRw0xcUEP1aNea8=','Auxiliar','2024-09-12 13:35:46','2026-12-09 04:52:39');
INSERT INTO `employees` VALUES (100,'Marco Sanchez','Marco','SJR','550000','marco@gmail.com','pbkdf2$120000$u203WyjA5eaIgYl+n0/Ybw==$RWUiOmEdOZCiPdUphwK3x3gl1P9U8wmDAyL04SYpKQY=','Administrador','2024-09-12 12:44:18','2026-12-09 04:52:40');
INSERT INTO `employees` VALUES (102,'Katia Morales','Katia','Calle 13','427000000','katia@gmail.com','pbkdf2$120000$lkJtZE2/rEEYHH5BNagH+g==$hhWHrp9R4jkgjZfPurICK2pcJk7LSyKEzcMvQcKTW44=','Administrador','2024-09-12 10:59:16','2026-12-09 04:52:40');
/*!40000 ALTER TABLE `employees` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `products`
--

DROP TABLE IF EXISTS `products`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `products` (
  `id` int NOT NULL AUTO_INCREMENT,
  `code` int NOT NULL,
  `name` varchar(60) NOT NULL,
  `description` varchar(255) DEFAULT NULL,
  `unit_price` decimal(10,2) NOT NULL DEFAULT '0.00',
  `product_quantity` int NOT NULL DEFAULT '0',
  `created` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `category_id` int DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `code_UNIQUE` (`code`),
  KEY `product_category_idx` (`category_id`),
  CONSTRAINT `product_category` FOREIGN KEY (`category_id`) REFERENCES `categories` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `chk_products_price` CHECK ((`unit_price` >= 0)),
  CONSTRAINT `chk_products_quantity` CHECK ((`product_quantity` >= 0))
) ENGINE=InnoDB AUTO_INCREMENT=6 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `products`
--

LOCK TABLES `products` WRITE;
/*!40000 ALTER TABLE `products` DISABLE KEYS */;
INSERT INTO `products` VALUES (1,5656,'Paracetamol','Dolor',36.00,12600,'2024-10-02 18:36:13','2024-10-03 11:57:02',3);
INSERT INTO `products` VALUES (2,5657,'Vaporru','Tos y Garganta',26.00,200,'2024-10-03 10:51:28','2024-10-03 11:41:48',1);
INSERT INTO `products` VALUES (4,5658,'Mentriolate','Para raspaduras y mas',60.00,170,'2024-10-07 11:38:18','2024-10-07 11:38:18',1);
INSERT INTO `products` VALUES (5,5659,'Iburoprofeno','Cabeza',56.00,170,'2024-10-07 12:21:36','2024-10-07 12:21:36',3);
/*!40000 ALTER TABLE `products` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `purchase_details`
--

DROP TABLE IF EXISTS `purchase_details`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `purchase_details` (
  `id` int NOT NULL AUTO_INCREMENT,
  `purchase_price` decimal(10,2) NOT NULL,
  `purchase_amount` int NOT NULL,
  `purchase_subtotal` decimal(12,2) NOT NULL,
  `purchase_id` int NOT NULL,
  `product_id` int NOT NULL,
  PRIMARY KEY (`id`),
  KEY `purchase_purchase_detail_idx` (`purchase_id`),
  KEY `product_purchase_detail_idx` (`product_id`),
  CONSTRAINT `product_purchase_detail` FOREIGN KEY (`product_id`) REFERENCES `products` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `purchase_purchase_detail` FOREIGN KEY (`purchase_id`) REFERENCES `purchases` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `chk_purchase_details_amount` CHECK ((`purchase_amount` > 0)),
  CONSTRAINT `chk_purchase_details_price` CHECK ((`purchase_price` >= 0))
) ENGINE=InnoDB AUTO_INCREMENT=16 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `purchase_details`
--

LOCK TABLES `purchase_details` WRITE;
/*!40000 ALTER TABLE `purchase_details` DISABLE KEYS */;
INSERT INTO `purchase_details` VALUES (5,18.00,145,2610.00,5,1);
INSERT INTO `purchase_details` VALUES (6,18.00,145,2610.00,5,2);
INSERT INTO `purchase_details` VALUES (7,20.00,55,1100.00,6,2);
INSERT INTO `purchase_details` VALUES (8,45.00,100,4500.00,6,4);
INSERT INTO `purchase_details` VALUES (9,40.00,45,1800.00,7,5);
INSERT INTO `purchase_details` VALUES (10,20.00,34,680.00,7,4);
INSERT INTO `purchase_details` VALUES (11,12.00,45,540.00,7,2);
INSERT INTO `purchase_details` VALUES (12,124.00,124,15376.00,7,1);
INSERT INTO `purchase_details` VALUES (13,123.00,12345,1518435.00,8,1);
INSERT INTO `purchase_details` VALUES (14,34.00,44,1496.00,8,4);
INSERT INTO `purchase_details` VALUES (15,12.00,134,1608.00,8,5);
/*!40000 ALTER TABLE `purchase_details` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `purchases`
--

DROP TABLE IF EXISTS `purchases`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `purchases` (
  `id` int NOT NULL AUTO_INCREMENT,
  `total` decimal(12,2) NOT NULL DEFAULT '0.00',
  `created` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `supplier_id` int NOT NULL,
  `employee_id` int NOT NULL,
  PRIMARY KEY (`id`),
  KEY `purchase_sepplier_idx` (`supplier_id`),
  KEY `purchase_employee_idx` (`employee_id`),
  KEY `idx_purchases_created` (`created`),
  CONSTRAINT `purchase_employee` FOREIGN KEY (`employee_id`) REFERENCES `employees` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `purchase_supplier` FOREIGN KEY (`supplier_id`) REFERENCES `suppliers` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `purchases`
--

LOCK TABLES `purchases` WRITE;
/*!40000 ALTER TABLE `purchases` DISABLE KEYS */;
INSERT INTO `purchases` VALUES (5,5220.00,'2024-10-07 12:00:49',1,102);
INSERT INTO `purchases` VALUES (6,5600.00,'2024-10-07 12:02:21',1,102);
INSERT INTO `purchases` VALUES (7,18396.00,'2024-10-07 12:22:48',1,102);
INSERT INTO `purchases` VALUES (8,1521539.00,'2024-10-07 13:06:53',1,102);
/*!40000 ALTER TABLE `purchases` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `sale_details`
--

DROP TABLE IF EXISTS `sale_details`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `sale_details` (
  `id` int NOT NULL AUTO_INCREMENT,
  `sale_quantity` int NOT NULL,
  `sale_price` decimal(10,2) NOT NULL,
  `sale_subtotal` decimal(12,2) NOT NULL,
  `product_id` int NOT NULL,
  `sale_id` int NOT NULL,
  PRIMARY KEY (`id`),
  KEY `sale_details_productos_idx` (`product_id`),
  KEY `sale_details_sales_idx` (`sale_id`),
  CONSTRAINT `sale_details_productos` FOREIGN KEY (`product_id`) REFERENCES `products` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `sale_details_sales` FOREIGN KEY (`sale_id`) REFERENCES `sales` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `chk_sale_details_price` CHECK ((`sale_price` >= 0)),
  CONSTRAINT `chk_sale_details_quantity` CHECK ((`sale_quantity` > 0))
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `sale_details`
--

LOCK TABLES `sale_details` WRITE;
/*!40000 ALTER TABLE `sale_details` DISABLE KEYS */;
INSERT INTO `sale_details` VALUES (1,14,36.00,504.00,1,1);
INSERT INTO `sale_details` VALUES (2,45,26.00,1170.00,2,1);
INSERT INTO `sale_details` VALUES (3,8,60.00,480.00,4,1);
INSERT INTO `sale_details` VALUES (4,9,56.00,504.00,5,2);
/*!40000 ALTER TABLE `sale_details` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `sales`
--

DROP TABLE IF EXISTS `sales`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `sales` (
  `id` int NOT NULL AUTO_INCREMENT,
  `sale_date` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `total` decimal(12,2) NOT NULL DEFAULT '0.00',
  `payment_method` varchar(20) NOT NULL DEFAULT 'Efectivo',
  `amount_paid` decimal(12,2) DEFAULT NULL COMMENT 'Importe recibido del cliente',
  `change_given` decimal(12,2) DEFAULT NULL COMMENT 'Cambio entregado',
  `customer_id` int NOT NULL,
  `employee_id` int NOT NULL,
  PRIMARY KEY (`id`),
  KEY `sales_customers_idx` (`customer_id`),
  KEY `sales_employees_idx` (`employee_id`),
  KEY `idx_sales_date` (`sale_date`),
  CONSTRAINT `sales_customers` FOREIGN KEY (`customer_id`) REFERENCES `customers` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `sales_employees` FOREIGN KEY (`employee_id`) REFERENCES `employees` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `sales`
--

LOCK TABLES `sales` WRITE;
/*!40000 ALTER TABLE `sales` DISABLE KEYS */;
INSERT INTO `sales` VALUES (1,'2024-10-10 16:14:26',2154.00,'Efectivo',NULL,NULL,203,102);
INSERT INTO `sales` VALUES (2,'2024-10-10 22:45:01',504.00,'Efectivo',NULL,NULL,203,102);
/*!40000 ALTER TABLE `sales` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `suppliers`
--

DROP TABLE IF EXISTS `suppliers`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `suppliers` (
  `id` int NOT NULL AUTO_INCREMENT,
  `name` varchar(60) NOT NULL,
  `description` varchar(255) DEFAULT NULL,
  `telephone` varchar(20) DEFAULT NULL,
  `address` varchar(60) DEFAULT NULL,
  `email` varchar(255) DEFAULT NULL,
  `city` varchar(60) DEFAULT NULL,
  `created` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `suppliers`
--

LOCK TABLES `suppliers` WRITE;
/*!40000 ALTER TABLE `suppliers` DISABLE KEYS */;
INSERT INTO `suppliers` VALUES (1,'Tecno Farma','Tecnologia de Medicamentos','55555','Nuevo Parque Industrial','TecnoFarma@Mexico.mx','San Juan Del rio','2024-10-02 13:22:25','2024-10-02 14:20:34');
INSERT INTO `suppliers` VALUES (2,'Scorpion','Farmacia de Todos','427122110000','Calle 13','Scorpion@gmail.com','San Juan Del rio','2024-10-02 13:43:55','2024-10-02 13:43:55');
/*!40000 ALTER TABLE `suppliers` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

