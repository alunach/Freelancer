-- MySQL dump 10.13  Distrib 8.0.22, for Win64 (x86_64)
--
-- Host: 127.0.0.1    Database: machelo
-- ------------------------------------------------------
-- Server version	8.0.22
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `machelo`
--

USE `machelo`;

--
-- Dumping data for table `comprobante`
--

INSERT INTO `comprobante` VALUES (1,'CLIENTES VARIOS','T001',1,'2021-05-04 17:15:25','',0,0,'Inactivo',1,'Efectivo','Activo','Venta','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(2,'','T001',1,'2021-05-04 17:15:25','',0,0,'Inactivo',1,'Efectivo','Activo','Compra','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(3,'','T004',1,'2021-05-04 17:25:02','',0,0,'Inactivo',1,'Efectivo','Activo','Egresos','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(5,'','T001',2,'2021-05-04 02:16:12','',0,0,'Inactivo',1,'Efectivo','Activo','Compra','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(7,'','T004',2,'2021-05-04 02:16:12','',0,0,'Inactivo',1,'Efectivo','Activo','Egresos','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(9,'CLIENTES VARIOS','T001',2,'2021-05-05 02:31:29','',0,0,'Inactivo',1,'Efectivo','Activo','Venta','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(10,'','T001',3,'2021-05-05 02:31:36','',0,0,'Inactivo',1,'Efectivo','Activo','Compra','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(11,'','T004',3,'2021-05-05 02:31:52','',0,0,'Inactivo',1,'Efectivo','Activo','Egresos','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0),(12,'CLIENTES VARIOS','T001',3,'2021-05-05 02:46:55','',0,0,'Inactivo',1,'Efectivo','Activo','Venta','Ticket',0,'Activo','Pendiente',NULL,NULL,'',NULL,'',NULL,0,'MAÑANA mañana',3,'','',NULL,0);

--
-- Dumping data for table `comprobante_data`
--


--
-- Dumping data for table `comprobante_has_comprobante`
--


--
-- Dumping data for table `comprobante_has_persona`
--

INSERT INTO `comprobante_has_persona` VALUES (1,1,'00000002',NULL),(2,2,'00000002',NULL),(3,3,'00000002',NULL),(5,5,'00000002',NULL),(7,7,'00000002',NULL),(9,9,'00000002',NULL),(10,10,'00000002',NULL),(11,11,'00000002',NULL),(12,12,'00000002',NULL);

--
-- Dumping data for table `comprobante_has_producto`
--

INSERT INTO `comprobante_has_producto` VALUES (1,1,2,2,84,0,'Pollos',NULL),(2,1,10,2,96,0,'Pollo + 1/4',NULL),(3,1,14,2,27.8,0,'1/4 Pollo + 1/2L de Chicha',NULL),(4,1,18,1,10,0,'Cocacola 2.25L',NULL),(5,1,20,1,9,0,'Inka Cola 2.25L',NULL),(6,1,24,1,1,0,'Vaso Pequeño de Chicha',NULL),(7,1,26,1,4,0,'Jarra de Chicha',NULL),(8,2,1,7,0,0,'Pollos',NULL),(9,3,33,1,500,0,'Gastos',NULL),(11,5,17,5,0,0,'Cocacola 2.25L',NULL),(12,5,19,5,0,0,'Inka Cola 2.25L',NULL),(13,5,29,5,0,0,'1/2 Inka/Coca',NULL),(14,5,31,5,0,0,'1/2 Fanta',NULL),(16,7,33,1,200,0,'Gastos',NULL),(18,9,2,1,42,0,'Pollos',NULL),(19,9,10,1,48,0,'Pollo + 1/4',NULL),(20,9,18,1,10,0,'Cocacola 2.25L',NULL),(21,9,20,1,9,0,'Inka Cola 2.25L',NULL),(22,10,17,1,0,0,'Cocacola 2.25L',NULL),(23,10,19,1,0,0,'Inka Cola 2.25L',NULL),(24,11,33,1,100,0,'Gastos',NULL),(25,12,18,2,0,0,'Cocacola 2.25L',NULL),(26,12,2,1,0,0,'Pollos',NULL),(27,12,10,1,0,0,'Pollo + 1/4',NULL),(28,12,20,1,0,0,'Inka Cola 2.25L',NULL);

--
-- Dumping data for table `datos`
--

INSERT INTO `datos` VALUES (174,591,582,2,8,12,3,'ALASPERUANAS','');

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

INSERT INTO `familia` VALUES (1,'POLLOS','Compra',1,1,NULL,NULL,NULL,'Activo',''),(2,'POLLOS','Venta',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'Activo',''),(3,'PROMOS','Compra',1,2,NULL,NULL,NULL,'Activo',''),(4,'PROMOS','Venta',1,2,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'Activo',''),(5,'RAPPI','Compra',1,3,NULL,NULL,NULL,'Activo',''),(6,'RAPPI','Venta',1,3,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'Activo',''),(7,'BEBIDAS','Compra',1,4,NULL,NULL,NULL,'Activo',''),(8,'BEBIDAS','Venta',1,4,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'Activo',''),(12,'CAJA','Egresos',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'Activo','');

--
-- Dumping data for table `grupo`
--

INSERT INTO `grupo` VALUES ('Establecimiento'),('Estado'),('Familia'),('Marca'),('Moneda'),('Mozo'),('Operacion'),('Pago'),('Regimen'),('Transaccion'),('Unidad'),('Zona'),('comprobante'),('comprobante_tipo'),('persona'),('persona_tipo'),('producto'),('producto_tipo');

--
-- Dumping data for table `impuesto`
--


--
-- Dumping data for table `ingrediente`
--


--
-- Dumping data for table `item`
--

INSERT INTO `item` VALUES ('Casa','Establecimiento'),('Principal','Establecimiento'),('Sucursal','Establecimiento'),('Activo','Estado'),('Anulado','Estado'),('Inactivo','Estado'),('Pendiente','Estado'),('Suspendido','Estado'),('General','Marca'),('Dolar','Moneda'),('Euro','Moneda'),('Sol','Moneda'),('Compra','Operacion'),('Egresos','Operacion'),('Venta','Operacion'),('Efectivo','Pago'),('Master Card','Pago'),('Visa','Pago'),('Detraccion','Regimen'),('Percepcion','Regimen'),('Retencion','Regimen'),('Eliminar','Transaccion'),('Ingresar','Transaccion'),('Modificar','Transaccion'),('JABAS','Unidad'),('KG','Unidad'),('ONZ','Unidad'),('POLLOS','Unidad'),('UNID','Unidad'),('Boleta','comprobante_tipo'),('Factura','comprobante_tipo'),('NCredito','comprobante_tipo'),('NPedido','comprobante_tipo'),('Salida','comprobante_tipo'),('Ticket','comprobante_tipo'),('Administrador','persona_tipo'),('Almacenero','persona_tipo'),('Cajero','persona_tipo'),('Cliente_DNI','persona_tipo'),('Cliente_RUC','persona_tipo'),('Empleado','persona_tipo'),('Master','persona_tipo'),('Proveedor','persona_tipo'),('Transportista','persona_tipo'),('Insumo','producto_tipo'),('Producto','producto_tipo');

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

INSERT INTO `persona` VALUES ('00000002',NULL,'benita','benita','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('00000003',NULL,'mañana','mañana','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('00000004',NULL,'tarde','tarde','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('00000005',NULL,'noche','noche','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Cajero',NULL,NULL),('04600000',NULL,'Lourdes','Lou','2000-01-01','000000000','000000000','2000-01-01','2000-01-01',NULL,'Activo','Administrador',NULL,NULL),('71200000',NULL,'Alexander','alex','2000-01-01','053483120','953627684','2000-01-01','2000-01-01',NULL,'Activo','Master',NULL,NULL);

--
-- Dumping data for table `persona_has_usuario`
--

INSERT INTO `persona_has_usuario` VALUES (1,'71200000',1),(2,'04600000',2),(3,'00000003',3),(4,'00000004',4),(5,'00000005',5),(6,'00000002',6);

--
-- Dumping data for table `producto`
--

INSERT INTO `producto` VALUES (1,'Pollos',1,'Compra',1,1,NULL,NULL,NULL,'',NULL,'Activo',1,1,NULL),(2,'Pollos',2,'Venta',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',42,'Activo',1,1,NULL),(3,'1/2 Pollo',1,'Compra',2,1,NULL,NULL,NULL,'',NULL,'Activo',1,0.5,NULL),(4,'1/2 Pollo',2,'Venta',2,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',23,'Activo',1,0.5,NULL),(5,'1/4 Pollo',1,'Compra',3,1,NULL,NULL,NULL,'',NULL,'Activo',1,0.25,NULL),(6,'1/4 Pollo',2,'Venta',3,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',12,'Activo',1,0.25,NULL),(7,'1/8 Pollo',1,'Compra',4,1,NULL,NULL,NULL,'',NULL,'Activo',1,0.125,NULL),(8,'1/8 Pollo',2,'Venta',4,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',9,'Activo',1,0.125,NULL),(9,'Pollo + 1/4',3,'Compra',1,1,NULL,NULL,NULL,'',NULL,'Activo',1,1.25,NULL),(10,'Pollo + 1/4',4,'Venta',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',48,'Activo',1,1.25,NULL),(11,'Pollo + Gaseosa 2L',3,'Compra',2,1,NULL,NULL,NULL,'',NULL,'Activo',1,1,NULL),(12,'Pollo + Gaseosa 2L',4,'Venta',2,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',47,'Activo',1,1,NULL),(13,'1/4 Pollo + 1/2L de Chicha',5,'Compra',1,1,NULL,NULL,NULL,'',NULL,'Activo',1,0.25,NULL),(14,'1/4 Pollo + 1/2L de Chicha',6,'Venta',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',13.9,'Activo',1,0.25,NULL),(15,'1/2 Pollo + 1L de Chicha',5,'Compra',2,1,NULL,NULL,NULL,'',NULL,'Activo',1,0.5,NULL),(16,'1/2 Pollo + 1L de Chicha',6,'Venta',2,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',26.9,'Activo',1,0.5,NULL),(17,'Cocacola 2.25L',7,'Compra',1,1,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(18,'Cocacola 2.25L',8,'Venta',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',10,'Activo',0,1,NULL),(19,'Inka Cola 2.25L',7,'Compra',2,1,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(20,'Inka Cola 2.25L',8,'Venta',2,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',9,'Activo',0,1,NULL),(21,'Vaso Grande de Chicha',7,'Compra',1,2,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(22,'Vaso Grande de Chicha',8,'Venta',1,2,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',2,'Activo',0,1,NULL),(23,'Vaso Pequeño de Chicha',7,'Compra',2,2,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(24,'Vaso Pequeño de Chicha',8,'Venta',2,2,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',1,'Activo',0,1,NULL),(25,'Jarra de Chicha',7,'Compra',3,2,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(26,'Jarra de Chicha',8,'Venta',3,2,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',4,'Activo',0,1,NULL),(27,'1/2L de Chicha',7,'Compra',4,2,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(28,'1/2L de Chicha',8,'Venta',4,2,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',2,'Activo',0,1,NULL),(29,'1/2 Inka/Coca',7,'Compra',3,1,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(30,'1/2 Inka/Coca',8,'Venta',3,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',3,'Activo',0,1,NULL),(31,'1/2 Fanta',7,'Compra',4,1,NULL,NULL,NULL,'',NULL,'Activo',0,1,NULL),(32,'1/2 Fanta',8,'Venta',4,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',3,'Activo',0,1,NULL),(33,'Gastos',12,'Egresos',1,1,'MS Shell Dlg 2,10,-1,5,75,0,0,0,0,0,Negrita',NULL,NULL,'',500,'Activo',0,1,NULL);

--
-- Dumping data for table `regimen`
--


--
-- Dumping data for table `resumen`
--


--
-- Dumping data for table `resumen_has_comprobante`
--


--
-- Dumping data for table `usuario`
--

INSERT INTO `usuario` VALUES (1,'alex','1234'),(2,'lourdes','5623'),(3,'mañana','1234'),(4,'tarde','1234'),(5,'noche','1234'),(6,'benita','1213');

--
-- Dumping data for table `zona_mesa`
--

/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2021-05-05 12:55:30
