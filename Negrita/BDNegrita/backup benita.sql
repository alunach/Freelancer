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

INSERT INTO `datos` VALUES (174,591,582,2,8,14,3,'ALASPERUANAS','');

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

INSERT INTO `grupo` VALUES ('Establecimiento'),('Estado'),('Familia'),('Marca'),('Moneda'),('Operacion'),('Pago'),('Regimen'),('Transaccion'),('Unidad'),('comprobante'),('comprobante_tipo'),('persona'),('persona_tipo'),('producto'),('producto_tipo');

--
-- Dumping data for table `impuesto`
--


--
-- Dumping data for table `ingrediente`
--


--
-- Dumping data for table `item`
--

INSERT INTO `item` VALUES ('Casa','Establecimiento'),('Principal','Establecimiento'),('Sucursal','Establecimiento'),('Activo','Estado'),('Anulado','Estado'),('Inactivo','Estado'),('Suspendido','Estado'),('General','Marca'),('Dolar','Moneda'),('Euro','Moneda'),('Sol','Moneda'),('Compra','Operacion'),('Venta','Operacion'),('Efectivo','Pago'),('Master Card','Pago'),('Visa','Pago'),('Detraccion','Regimen'),('Percepcion','Regimen'),('Retencion','Regimen'),('Eliminar','Transaccion'),('Ingresar','Transaccion'),('Modificar','Transaccion'),('JABAS','Unidad'),('KG','Unidad'),('ONZ','Unidad'),('POLLOS','Unidad'),('UNID','Unidad'),('Boleta','comprobante_tipo'),('Factura','comprobante_tipo'),('NPedido','comprobante_tipo'),('Salida','comprobante_tipo'),('Ticket','comprobante_tipo'),('Administrador','persona_tipo'),('Almacenero','persona_tipo'),('Cajero','persona_tipo'),('Cliente_DNI','persona_tipo'),('Cliente_RUC','persona_tipo'),('Empleado','persona_tipo'),('Master','persona_tipo'),('Proveedor','persona_tipo'),('Transportista','persona_tipo'),('Insumo','producto_tipo'),('Producto','producto_tipo');

--
-- Dumping data for table `mesa`
--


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

INSERT INTO `persona` VALUES ('00000001',NULL,'Alex','caja1','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('00000002',NULL,'Jorge','caja2','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('00000003',NULL,'Ivan','caja3','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('04600000',NULL,'Lourdes','Lou','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Administrador',NULL,NULL),('71200000',NULL,'Alexander','alex','2000-01-01','053483120','953627684','2000-01-01','2000-01-01',NULL,'Activo','Master',NULL,NULL);

--
-- Dumping data for table `persona_has_usuario`
--

INSERT INTO `persona_has_usuario` VALUES (9,'71200000',1),(10,'04600000',2),(11,'00000001',3),(12,'00000002',4),(13,'00000003',5);

--
-- Dumping data for table `piso`
--


--
-- Dumping data for table `producto`
--

INSERT INTO `producto` VALUES (1,'MENU',1,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(2,'MENU',2,'Venta',1,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(3,'SEGUNDO',1,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(4,'SEGUNDO',2,'Venta',2,1,NULL,NULL,NULL,'',7,'Activo',0,1,NULL),(5,'ENTRADA',1,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(6,'ENTRADA',2,'Venta',3,1,NULL,NULL,NULL,'',6,'Activo',0,1,NULL),(7,'GASEOSA 1L',3,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(8,'GASEOSA 1L',4,'Venta',1,1,NULL,NULL,NULL,'',6,'Activo',0,1,NULL),(9,'GASEOSA 1/2L',3,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(10,'GASEOSA 1/2L',4,'Venta',2,1,NULL,NULL,NULL,'',3,'Activo',0,1,NULL),(11,'ESCOCESA 1/2L',3,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(12,'ESCOCESA 1/2L',4,'Venta',3,1,NULL,NULL,NULL,'',3.5,'Activo',0,1,NULL),(13,'EXTRACTO DE NARANJA',3,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(14,'EXTRACTO DE NARANJA',4,'Venta',4,1,NULL,NULL,NULL,'',4,'Activo',0,1,NULL),(15,'JUGO CHICO',3,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(16,'JUGO CHICO',4,'Venta',5,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(17,'JUGO MEDIO',3,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(18,'JUGO MEDIO',4,'Venta',6,1,NULL,NULL,NULL,'',3,'Activo',0,1,NULL),(19,'JUGO GRANDE',3,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(20,'JUGO GRANDE',4,'Venta',7,1,NULL,NULL,NULL,'',5,'Activo',0,1,NULL),(21,'CHICHA MORADA',3,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(22,'CHICHA MORADA',4,'Venta',1,2,NULL,NULL,NULL,'',7,'Activo',0,1,NULL),(23,'TE',3,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(24,'TE',4,'Venta',2,2,NULL,NULL,NULL,'',1,'Activo',0,1,NULL),(25,'CAFE',3,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(26,'CAFE',4,'Venta',3,2,NULL,NULL,NULL,'',1,'Activo',0,1,NULL),(27,'AGUA SAN LUIS',3,'Compra',4,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(28,'AGUA SAN LUIS',4,'Venta',4,2,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(29,'BISTEK MONTADO MEDIO',5,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(30,'BISTEK MONTADO MEDIO',6,'Venta',1,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(31,'BISTECK MONTADO ENTERO',5,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(32,'BISTECK MONTADO ENTERO',6,'Venta',2,1,NULL,NULL,NULL,'',16,'Activo',0,1,NULL),(33,'LOMO SALTADO MEDIO',5,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(34,'LOMO SALTADO MEDIO',6,'Venta',3,1,NULL,NULL,NULL,'',11,'Activo',0,1,NULL),(35,'LOMO SALTADO ENTERO',5,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(36,'LOMO SALTADO ENTERO',6,'Venta',4,1,NULL,NULL,NULL,'',16,'Activo',0,1,NULL),(37,'POLLO BROASTER MEDIO',5,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(38,'POLLO BROASTER MEDIO',6,'Venta',5,1,NULL,NULL,NULL,'',9,'Activo',0,1,NULL),(39,'POLLO BROASTER ENTERO',5,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(40,'POLLO BROASTER ENTERO',6,'Venta',6,1,NULL,NULL,NULL,'',16,'Activo',0,1,NULL),(41,'POLLO A LA PLANCHA MEDIO',5,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(42,'POLLO A LA PLANCHA MEDIO',6,'Venta',7,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(43,'POLLO A LA PLANCHA ENTERO',5,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(44,'POLLO A LA PLANCHA ENTERO',6,'Venta',8,1,NULL,NULL,NULL,'',17,'Activo',0,1,NULL),(45,'SALTADO DE POLLO',5,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(46,'SALTADO DE POLLO',6,'Venta',9,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(47,'PARRILLADA OFERTA',7,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(48,'PARRILLADA OFERTA',8,'Venta',1,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(49,'PARRILLADA SIMPLE',7,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(50,'PARRILLADA SIMPLE',8,'Venta',2,1,NULL,NULL,NULL,'',13,'Activo',0,1,NULL),(51,'PARRILLADA ESPECIAL',7,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(52,'PARRILLADA ESPECIAL',8,'Venta',3,1,NULL,NULL,NULL,'',20,'Activo',0,1,NULL),(53,'PORCIO DE ARROZ',5,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(54,'PORCIO DE ARROZ',6,'Venta',1,2,NULL,NULL,NULL,'',3,'Activo',0,1,NULL),(55,'CHICHARRON DE CHANCHO PORCION',7,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(56,'CHICHARRON DE CHANCHO PORCION',8,'Venta',4,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(57,'CHICHARRON DE CHANCHO MEDIO',7,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(58,'CHICHARRON DE CHANCHO MEDIO',8,'Venta',5,1,NULL,NULL,NULL,'',15,'Activo',0,1,NULL),(59,'CHICHARRON DE CHANCHO ENTERO',7,'Compra',6,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(60,'CHICHARRON DE CHANCHO ENTERO',8,'Venta',6,1,NULL,NULL,NULL,'',25,'Activo',0,1,NULL),(61,'SALCHIPAPA',7,'Compra',1,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(62,'SALCHIPAPA',8,'Venta',1,2,NULL,NULL,NULL,'',5,'Activo',0,1,NULL),(63,'SALCHIPAPA ENTERA',7,'Compra',2,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(64,'SALCHIPAPA ENTERA',8,'Venta',2,2,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(65,'CAPARINAS',7,'Compra',7,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(66,'CAPARINAS',8,'Venta',7,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(67,'CAPARINAS ESPECIAL MORENA',7,'Compra',8,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(68,'CAPARINAS ESPECIAL MORENA',8,'Venta',8,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(69,'ANTICUCHO',7,'Compra',9,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(70,'ANTICUCHO',8,'Venta',9,1,NULL,NULL,NULL,'',10,'Activo',0,1,NULL),(71,'ANTICUCHO FILETE',7,'Compra',10,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(72,'ANTICUCHO FILETE',8,'Venta',10,1,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(73,'ANTICUCHO DOBLE',7,'Compra',11,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(74,'ANTICUCHO DOBLE',8,'Venta',11,1,NULL,NULL,NULL,'',16,'Activo',0,1,NULL),(75,'BUÑUELOS',7,'Compra',3,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(76,'BUÑUELOS',8,'Venta',3,2,NULL,NULL,NULL,'',5,'Activo',0,1,NULL),(77,'PICARONES',7,'Compra',4,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(78,'PICARONES',8,'Venta',4,2,NULL,NULL,NULL,'',5,'Activo',0,1,NULL),(79,'SALCHIPOLLO',7,'Compra',5,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(80,'SALCHIPOLLO',8,'Venta',5,2,NULL,NULL,NULL,'',12,'Activo',0,1,NULL),(81,'MIXTO CAPARINAS Y ANTICUCHOS',7,'Compra',12,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(82,'MIXTO CAPARINAS Y ANTICUCHOS',8,'Venta',12,1,NULL,NULL,NULL,'',18,'Activo',0,1,NULL),(83,'SANDWICH CH. DE CHANCHO',9,'Compra',1,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(84,'SANDWICH CH. DE CHANCHO',10,'Venta',1,1,NULL,NULL,NULL,'',4,'Activo',0,1,NULL),(85,'SANDWICH DE POLLO',9,'Compra',2,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(86,'SANDWICH DE POLLO',10,'Venta',2,1,NULL,NULL,NULL,'',3,'Activo',0,1,NULL),(87,'SANDWICH DE PALTA',9,'Compra',3,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(88,'SANDWICH DE PALTA',10,'Venta',3,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(89,'SANDWICH DE QUESO',9,'Compra',4,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(90,'SANDWICH DE QUESO',10,'Venta',4,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(91,'SANDWICH DE HUEVO',9,'Compra',5,1,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(92,'SANDWICH DE HUEVO',10,'Venta',5,1,NULL,NULL,NULL,'',2,'Activo',0,1,NULL),(93,'GASEOSA PERSONAL',3,'Compra',5,2,NULL,NULL,NULL,'',0,'Activo',0,1,NULL),(94,'GASEOSA PERSONAL',4,'Venta',5,2,NULL,NULL,NULL,'',2,'Activo',0,1,NULL);

--
-- Dumping data for table `regimen`
--


--
-- Dumping data for table `usuario`
--

INSERT INTO `usuario` VALUES (1,'alex','1234'),(2,'lourdes','5623'),(3,'caja1','1234'),(4,'caja2','1234'),(5,'caja3','1234');
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2020-06-18 17:22:44
