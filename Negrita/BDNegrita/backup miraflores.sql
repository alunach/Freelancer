-- MySQL dump 10.13  Distrib 8.0.18, for Win64 (x86_64)
--
-- Host: 127.0.0.1    Database: negrita
-- ------------------------------------------------------
-- Server version	8.0.18
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `negrita`
--

USE `negrita`;

--
-- Dumping data for table `comprobante`
--


--
-- Dumping data for table `comprobante_data`
--


--
-- Dumping data for table `comprobante_has_comprobante`
--


--
-- Dumping data for table `comprobante_has_persona`
--


--
-- Dumping data for table `comprobante_has_producto`
--


--
-- Dumping data for table `datos`
--

INSERT INTO `datos` VALUES (174,591,582,2,8,14,3,'SIN INTERNET','');

--
-- Dumping data for table `direccion`
--


--
-- Dumping data for table `divisa`
--


--
-- Dumping data for table `excel_config`
--


--
-- Dumping data for table `familia`
--

INSERT INTO `familia` VALUES (1,'ALMUERZOS','Compra',1,1,NULL,NULL,NULL,'Activo',''),(2,'ALMUERZOS','Venta',1,1,NULL,NULL,NULL,'Activo',''),(3,'BEBIDAS','Compra',1,2,NULL,NULL,NULL,'Activo',''),(4,'BEBIDAS','Venta',1,2,NULL,NULL,NULL,'Activo',''),(5,'ESPECIALES','Compra',1,3,NULL,NULL,NULL,'Activo',''),(6,'ESPECIALES','Venta',1,3,NULL,NULL,NULL,'Activo',''),(7,'EXTRAS 1','Compra',1,4,NULL,NULL,NULL,'Activo',''),(8,'EXTRAS 1','Venta',1,4,NULL,NULL,NULL,'Activo',''),(9,'EXTRAS 2','Compra',1,5,NULL,NULL,NULL,'Activo',''),(10,'EXTRAS 2','Venta',1,5,NULL,NULL,NULL,'Activo','');

--
-- Dumping data for table `grupo`
--

INSERT INTO `grupo` VALUES ('Establecimiento'),('Estado'),('Familia'),('Marca'),('Medida'),('Moneda'),('Operacion'),('Pago'),('Producto'),('Regimen'),('Unidad'),('comprobante_operacion'),('comprobante_tipo'),('persona_tipo'),('producto_tipo');

--
-- Dumping data for table `impuesto`
--


--
-- Dumping data for table `ingrediente`
--


--
-- Dumping data for table `item`
--

INSERT INTO `item` VALUES ('Casa','Establecimiento'),('Principal','Establecimiento'),('Sucursal','Establecimiento'),('Activo','Estado'),('Anulado','Estado'),('Inactivo','Estado'),('Observacion','Estado'),('Pendiente','Estado'),('Resumen','Estado'),('Suspendido','Estado'),('Dolar','Moneda'),('Euro','Moneda'),('Sol','Moneda'),('A titulo gratuito','Pago'),('Efectivo','Pago'),('IZIPay','Pago'),('Master Card','Pago'),('Visa','Pago'),('Detraccion','Regimen'),('Percepcion','Regimen'),('Retencion','Regimen'),('UND','Unidad'),('Baja','comprobante_operacion'),('Compra','comprobante_operacion'),('Egresos','comprobante_operacion'),('Ingreso','comprobante_operacion'),('Personal','comprobante_operacion'),('Venta','comprobante_operacion'),('Boleta','comprobante_tipo'),('Factura','comprobante_tipo'),('NCredito','comprobante_tipo'),('Ticket','comprobante_tipo'),('Administrador','persona_tipo'),('Cajero','persona_tipo'),('Cliente_Conductor','persona_tipo'),('Cliente_DNI','persona_tipo'),('Cliente_RUC','persona_tipo'),('Empleado','persona_tipo'),('Master','persona_tipo'),('Proveedor','persona_tipo'),('Servicio','persona_tipo'),('Transportista','persona_tipo'),('Producto_Final','producto_tipo');

--
-- Dumping data for table `mesa`
--

-- INSERT INTO `mesa` VALUES (12,1,0,1,0),(13,2,0,0,0);

--
-- Dumping data for table `modificables`
--


--
-- Dumping data for table `pago`
--


--
-- Dumping data for table `per_dir`
--


--
-- Dumping data for table `persona`
--

INSERT INTO `persona` VALUES ('00000000',NULL,'Jorge','jorge','2000-01-01','000000000','000000000','2000-01-01','2000-01-01','billmcquack.peru@gmail.com','Activo','Master',NULL,NULL),('00000002',NULL,'Leal','leal','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('20498590587',NULL,'POLLERIA EL POLLO LEAL E.I.R.L.',NULL,NULL,'',NULL,NULL,NULL,'','Activo','Cliente_DNI','PZA.PLAZA UMACHIRI NRO. 402 (PARQUE UMACHIRI) AREQUIPA - AREQUIPA - MARIANO MELGAR',NULL),('71200000',NULL,'Alexander Gabriel, Luna Choquecota','alex','2000-01-01','053483120','953627684','2000-01-01','2000-01-01','lordalex27@gmail.com','Activo','Administrador',NULL,NULL),('76631698',NULL,'CHOQUETICO ALVAREZ DIEGO ARMANDO',NULL,NULL,'',NULL,NULL,NULL,'','Activo','Cliente_DNI','',NULL),('76631699',NULL,'CRUZ PANCCA SASSHIRA LESLY',NULL,NULL,'',NULL,NULL,NULL,'','Activo','Cliente_DNI','',NULL);

--
-- Dumping data for table `persona_has_usuario`
--

INSERT INTO `persona_has_usuario` VALUES (1,'00000000',1),(2,'71200000',2),(3,'00000002',3);

--
-- Dumping data for table `piso`
--

-- INSERT INTO `piso` VALUES (3,1,0,0),(4,2,0,1),(5,3,0,2);

--
-- Dumping data for table `producto`
--

INSERT INTO `producto` VALUES (1,'CHAQUE + SEGUNDO',1,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(2,'CHAQUE + SEGUNDO',2,'Venta',1,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(3,'CHAIRO + SEGUNDO',1,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(4,'CHAIRO + SEGUNDO',2,'Venta',2,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(5,'CHOCHOCA + SEGUNDO',1,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(6,'CHOCHOCA + SEGUNDO',2,'Venta',3,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(7,'CALDO BLANCO + SEGUNDO',1,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(8,'CALDO BLANCO + SEGUNDO',2,'Venta',4,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(9,'MENESTRON + SEGUNDO',1,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(10,'MENESTRON + SEGUNDO',2,'Venta',5,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(11,'CHUÑO MOLIDO + SEGUNDO',1,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(12,'CHUÑO MOLIDO + SEGUNDO',2,'Venta',6,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(13,'CHUPE DE PESCADO + SEGUNDO',1,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(14,'CHUPE DE PESCADO + SEGUNDO',2,'Venta',7,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(15,'PEBRE DE GALLINA + SEGUNDO',1,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(16,'PEBRE DE GALLINA + SEGUNDO',2,'Venta',8,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(17,'PEBRE DE POLLO + SEGUNDO',1,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(18,'PEBRE DE POLLO + SEGUNDO',2,'Venta',9,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(19,'PEBRE DE CARNE + SEGUNDO',1,'Compra',10,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(20,'PEBRE DE CARNE + SEGUNDO',2,'Venta',10,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(21,'MENU CRIOLLO',1,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(22,'MENU CRIOLLO',2,'Venta',1,2,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(23,'SEGUNDO EJECUTIVO',1,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(24,'SEGUNDO EJECUTIVO',2,'Venta',2,2,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(25,'SEGUNDO CRIOLLO',1,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(26,'SEGUNDO CRIOLLO',2,'Venta',3,2,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(27,'JUGO MEDIO',3,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(28,'JUGO MEDIO',4,'Venta',1,1,NULL,NULL,NULL,'',6,'Activo',0,1,NULL),(29,'JUGO JARRA',3,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(30,'JUGO JARRA',4,'Venta',2,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(31,'JUGO MEDIO C/LECHE',3,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(32,'JUGO MEDIO C/LECHE',4,'Venta',3,1,NULL,NULL,NULL,'',8,'Activo',0,1,NULL),(33,'JUGO JARRA C/LECHE',3,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(34,'JUGO JARRA C/LECHE',4,'Venta',4,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(35,'JUGO MEDIO D/PAPAYA',3,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(36,'JUGO MEDIO D/PAPAYA',4,'Venta',5,1,NULL,NULL,NULL,'',8,'Activo',0,1,NULL),(37,'JUGO JARRA D/PAPAYA',3,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(38,'JUGO JARRA D/PAPAYA',4,'Venta',6,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(39,'JUGO MEDIO D/PIÑA',3,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(40,'JUGO MEDIO D/PIÑA',4,'Venta',7,1,NULL,NULL,NULL,'',8,'Activo',0,1,NULL),(41,'JUGO JARRA D/PIÑA',3,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(42,'JUGO JARRA D/PIÑA',4,'Venta',8,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(43,'GASEOSA PERSONAL',3,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(44,'GASEOSA PERSONAL',4,'Venta',1,2,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(45,'GASEOSA 1/2 LT.',3,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(46,'GASEOSA 1/2 LT.',4,'Venta',2,2,NULL,NULL,NULL,'',3.5,'Activo',0,1,NULL),(47,'GASEOSA LITRO',3,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(48,'GASEOSA LITRO',4,'Venta',3,2,NULL,NULL,NULL,'',6.5,'Activo',0,1,NULL),(49,'GASEOSA 2 1/4 LT.',3,'Compra',4,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(50,'GASEOSA 2 1/4 LT.',4,'Venta',4,2,NULL,NULL,NULL,'',9,'Activo',0,1,NULL),(51,'GASEOSA PER. PARA PER.',3,'Compra',5,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(52,'GASEOSA PER. PARA PER.',4,'Venta',5,2,NULL,NULL,NULL,'',1.5,'Activo',0,1,NULL),(53,'GASEOSA 1/2 LT. PARA PER.',3,'Compra',6,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(54,'GASEOSA 1/2 LT. PARA PER.',4,'Venta',6,2,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(55,'MATE',3,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(56,'MATE',4,'Venta',9,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(57,'TE',3,'Compra',10,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(58,'TE',4,'Venta',10,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(59,'CAFE',3,'Compra',11,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(60,'CAFE',4,'Venta',11,1,NULL,NULL,NULL,'',2.5,'Activo',0,1,NULL),(61,'ESCOCESA PERSONAL',3,'Compra',7,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(62,'ESCOCESA PERSONAL',4,'Venta',7,2,NULL,NULL,NULL,'',2.5,'Activo',0,1,NULL),(63,'ESCOCESA 1/2 LT.',3,'Compra',8,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(64,'ESCOCESA 1/2 LT.',4,'Venta',8,2,NULL,NULL,NULL,'',3.5,'Activo',0,1,NULL),(65,'ESCOCESA 1 LT.',3,'Compra',9,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(66,'ESCOCESA 1 LT.',4,'Venta',9,2,NULL,NULL,NULL,'',6.5,'Activo',0,1,NULL),(67,'ESCOCESA 1 1/2 LT.',3,'Compra',10,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(68,'ESCOCESA 1 1/2 LT.',4,'Venta',10,2,NULL,NULL,NULL,'',8,'Activo',0,1,NULL),(69,'ESCOCESA 2 1/4 LT.',3,'Compra',11,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(70,'ESCOCESA 2 1/4 LT.',4,'Venta',11,2,NULL,NULL,NULL,'',9.5,'Activo',0,1,NULL),(71,'CHICHA MORADA MEDIO',3,'Compra',1,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(72,'CHICHA MORADA MEDIO',4,'Venta',1,3,NULL,NULL,NULL,'',4.5,'Activo',0,1,NULL),(73,'CHICHA MORADA JARRA',3,'Compra',2,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(74,'CHICHA MORADA JARRA',4,'Venta',2,3,NULL,NULL,NULL,'',9,'Activo',0,1,NULL),(75,'CHICHA MORADA VASO',3,'Compra',3,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(76,'CHICHA MORADA VASO',4,'Venta',3,3,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(77,'CHICHA D/JORA MEDIO',3,'Compra',4,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(78,'CHICHA D/JORA MEDIO',4,'Venta',4,3,NULL,NULL,NULL,'',3,'Activo',0,1,NULL),(79,'CHICHA D/JORA JARRA',3,'Compra',5,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(80,'CHICHA D/JORA JARRA',4,'Venta',5,3,NULL,NULL,NULL,'',6,'Activo',0,1,NULL),(81,'CHICHA D/JORA VASO',3,'Compra',6,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(82,'CHICHA D/JORA VASO',4,'Venta',6,3,NULL,NULL,NULL,'',1.5,'Activo',0,1,NULL),(83,'AGUA MINERAL SAN LUIS',3,'Compra',12,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(84,'AGUA MINERAL SAN LUIS',4,'Venta',12,2,NULL,NULL,NULL,'',2.5,'Activo',0,1,NULL),(85,'AGUA MINERAL',3,'Compra',13,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(86,'AGUA MINERAL',4,'Venta',13,2,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(87,'CHICHA M. FROZEN JARRA',3,'Compra',7,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(88,'CHICHA M. FROZEN JARRA',4,'Venta',7,3,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(89,'CHANCHO AL HORNO + PAPAS DORADAS + SARZA',5,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(90,'CHANCHO AL HORNO + PAPAS DORADAS + SARZA',6,'Venta',1,1,NULL,NULL,NULL,'',20,'Activo',0,1,NULL),(91,'ROCOTO RELLENO + PASTEL DE PAPAS',5,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(92,'ROCOTO RELLENO + PASTEL DE PAPAS',6,'Venta',2,1,NULL,NULL,NULL,'',21,'Activo',0,1,NULL),(93,'SARZA PATITAS',5,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(94,'SARZA PATITAS',6,'Venta',3,1,NULL,NULL,NULL,'',19,'Activo',0,1,NULL),(95,'SARZA SENCA',5,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(96,'SARZA SENCA',6,'Venta',4,1,NULL,NULL,NULL,'',19,'Activo',0,1,NULL),(97,'SARZA PATITAS PORCION',5,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(98,'SARZA PATITAS PORCION',6,'Venta',5,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(99,'SARZA SENCA PORCION',5,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(100,'SARZA SENCA PORCION',6,'Venta',6,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(101,'PASTEL DE PAPAS',5,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(102,'PASTEL DE PAPAS',6,'Venta',7,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(103,'PASTEL DE TALLARIN AL HORNO',5,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(104,'PASTEL DE TALLARIN AL HORNO',6,'Venta',8,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(105,'SOLTERO DE QUESO',5,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(106,'SOLTERO DE QUESO',6,'Venta',9,1,NULL,NULL,NULL,'',19,'Activo',0,1,NULL),(107,'CUY CHACTADO + PAPA + CHOCLO + ENSALADA CRIOLLA',5,'Compra',10,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(108,'CUY CHACTADO + PAPA + CHOCLO + ENSALADA CRIOLLA',6,'Venta',10,1,NULL,NULL,NULL,'',42,'Activo',0,1,NULL),(109,'ARROZ CON PATO',5,'Compra',11,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(110,'ARROZ CON PATO',6,'Venta',11,1,NULL,NULL,NULL,'',24,'Activo',0,1,NULL),(111,'RACHI DE PANZA',5,'Compra',12,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(112,'RACHI DE PANZA',6,'Venta',12,1,NULL,NULL,NULL,'',18,'Activo',0,1,NULL),(113,'AMERICANO SIMPLE',5,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(114,'AMERICANO SIMPLE',6,'Venta',1,2,NULL,NULL,NULL,'',22,'Activo',0,1,NULL),(115,'AMERICANO DOBLE',5,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(116,'AMERICANO DOBLE',6,'Venta',2,2,NULL,NULL,NULL,'',25,'Activo',0,1,NULL),(117,'AMERICANO TRIPLE',5,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(118,'AMERICANO TRIPLE',6,'Venta',3,2,NULL,NULL,NULL,'',38,'Activo',0,1,NULL),(119,'AMERICANO ESPECIAL',5,'Compra',4,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(120,'AMERICANO ESPECIAL',6,'Venta',4,2,NULL,NULL,NULL,'',32,'Activo',0,1,NULL),(121,'CALDO D/LOMOS',7,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(122,'CALDO D/LOMOS',8,'Venta',1,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(123,'CALDO D/POLLO MEDIO',7,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(124,'CALDO D/POLLO MEDIO',8,'Venta',2,1,NULL,NULL,NULL,'',9,'Activo',0,1,NULL),(125,'CALDO D/POLLO',7,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(126,'CALDO D/POLLO',8,'Venta',3,1,NULL,NULL,NULL,'',13,'Activo',0,1,NULL),(127,'CALDO D/GALLINA',7,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(128,'CALDO D/GALLINA',8,'Venta',4,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(129,'ADOBO A LO ANTAÑO',7,'Compra',7,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(130,'ADOBO A LO ANTAÑO',8,'Venta',7,2,NULL,NULL,NULL,'',13,'Activo',0,1,NULL),(131,'EMOLIENTE JARRA',3,'Compra',8,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(132,'EMOLIENTE JARRA',4,'Venta',8,3,NULL,NULL,NULL,'',6,'Activo',0,1,NULL),(133,'EMOLIENTE VASO',3,'Compra',9,3,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(134,'EMOLIENTE VASO',4,'Venta',9,3,NULL,NULL,NULL,'',1.5,'Activo',0,1,NULL),(135,'CHANCHO AL HORNO + PASTEL DE PAPAS',5,'Compra',6,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(136,'CHANCHO AL HORNO + PASTEL DE PAPAS',6,'Venta',6,2,NULL,NULL,NULL,'',30,'Activo',0,1,NULL),(139,'POLLO DORADO',7,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(140,'POLLO DORADO',8,'Venta',5,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(141,'POLLO BROASTER',7,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(142,'POLLO BROASTER',8,'Venta',6,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(143,'LOMO SALTADO MEDIO',7,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(144,'LOMO SALTADO MEDIO',8,'Venta',7,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(145,'LOMO SALTADO',7,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(146,'LOMO SALTADO',8,'Venta',8,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(147,'SALTADO D/POLLO MEDIO',7,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(148,'SALTADO D/POLLO MEDIO',8,'Venta',9,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(149,'SALTADO DE POLLO',7,'Compra',10,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(150,'SALTADO DE POLLO',8,'Venta',10,1,NULL,NULL,NULL,'',16,'Activo',0,1,NULL),(151,'BISTECK MONTADO MEDIO',7,'Compra',11,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(152,'BISTECK MONTADO MEDIO',8,'Venta',11,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(153,'BISTECK MONTADO',7,'Compra',12,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(154,'BISTECK MONTADO',8,'Venta',12,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(155,'MILANESA D/POLLO MEDIO',7,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(156,'MILANESA D/POLLO MEDIO',8,'Venta',1,2,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(157,'MILANESA D/POLLO',7,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(158,'MILANESA D/POLLO',8,'Venta',2,2,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(159,'BISTECK A LO POBRE',7,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(160,'BISTECK A LO POBRE',8,'Venta',3,2,NULL,NULL,NULL,'',17,'Activo',0,1,NULL),(161,'CHULETA D/RES',7,'Compra',4,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(162,'CHULETA D/RES',8,'Venta',4,2,NULL,NULL,NULL,'',14,'Activo',0,1,NULL),(163,'CHULETA D/CHANCHO',7,'Compra',5,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(164,'CHULETA D/CHANCHO',8,'Venta',5,2,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(165,'ANTICUCHO',7,'Compra',6,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(166,'ANTICUCHO',8,'Venta',6,2,NULL,NULL,NULL,'',13,'Activo',0,1,NULL),(167,'SALCHIPAPA',9,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(168,'SALCHIPAPA',10,'Venta',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(169,'MALAYA DORADO',5,'Compra',7,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(170,'MALAYA DORADO',6,'Venta',7,2,NULL,NULL,NULL,'',28,'Activo',0,1,NULL),(171,'COSTILLAR DORADO + PASTEL D/PAPA + SARZA',5,'Compra',8,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(172,'COSTILLAR DORADO + PASTEL D/PAPA + SARZA',6,'Venta',8,2,NULL,NULL,NULL,'',30,'Activo',0,1,NULL),(173,'ESTOFADO DE RES',5,'Compra',9,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(174,'ESTOFADO DE RES',6,'Venta',9,2,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(175,'PORCIO DE TORREJITAS',5,'Compra',10,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(176,'PORCIO DE TORREJITAS',6,'Venta',10,2,NULL,NULL,NULL,'',9,'Activo',0,1,NULL),(177,'PORCION DE PAN',7,'Compra',8,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(178,'PORCION DE PAN',8,'Venta',8,2,NULL,NULL,NULL,'',1,'Activo',0,1,NULL),(179,'ARROZ A LA CUBANA',5,'Compra',5,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(180,'ARROZ A LA CUBANA',6,'Venta',5,2,NULL,NULL,NULL,'',9.5,'Activo',0,1,NULL);

--
-- Dumping data for table `regimen`
--


--
-- Dumping data for table `usuario`
--

INSERT INTO `usuario` VALUES (1,'lourdes','5623'),(2,'alex','1213'),(3,'res','1234');
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2020-06-18 10:44:25
