-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Servidor: 127.0.0.1
-- Tiempo de generación: 01-12-2026 a las 16:16:56
-- Versión del servidor: 10.4.32-MariaDB
-- Versión de PHP: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Base de datos: `reto_iot`
--

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `antecedentes`
--

CREATE TABLE `antecedentes` (
  `username` varchar(100) NOT NULL,
  `descripcion` varchar(500) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `biometrico`
--

CREATE TABLE `biometrico` (
  `idSensor` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `idBiometrico` bigint(64) NOT NULL,
  `username` varchar(100) NOT NULL,
  `tiempoRegistro` datetime NOT NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `caidas`
--

CREATE TABLE `caidas` (
  `idSensor` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `idBiometrico` bigint(64) NOT NULL,
  `username` varchar(100) NOT NULL,
  `acc_X` float NOT NULL,
  `acc_Y` float NOT NULL,
  `acc_Z` float NOT NULL,
  `rot_X` float NOT NULL,
  `rot_Y` float NOT NULL,
  `rot_Z` float NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `contacto`
--

CREATE TABLE `contacto` (
  `username` varchar(100) NOT NULL,
  `rol` varchar(50) NOT NULL,
  `cedula` varchar(10) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `correos`
--

CREATE TABLE `correos` (
  `username` varchar(100) NOT NULL,
  `mail` varchar(100) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `dispositivo`
--

CREATE TABLE `dispositivo` (
  `idDispositivo` int(8) NOT NULL,
  `config` text DEFAULT NULL,
  `modelo` varchar(50) NOT NULL,
  `username` varchar(100) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `dispositivopersona`
--

CREATE TABLE `dispositivopersona` (
  `idDispositivo` int(8) NOT NULL,
  `username` varchar(100) NOT NULL,
  `tiempo` datetime NOT NULL DEFAULT current_timestamp(),
  `tipo` tinytext NOT NULL,
  `descripcion` text NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `frecuenciascardiacas`
--

CREATE TABLE `frecuenciascardiacas` (
  `idSensor` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `idBiometrico` bigint(64) NOT NULL,
  `username` varchar(100) NOT NULL,
  `frecuenciaCardiaca` int(3) NOT NULL
) ;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `oximetria`
--

CREATE TABLE `oximetria` (
  `idSensor` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `idBiometrico` bigint(64) NOT NULL,
  `username` varchar(100) NOT NULL,
  `oximetria` int(3) NOT NULL
) ;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `persona`
--

CREATE TABLE `persona` (
  `username` varchar(100) NOT NULL,
  `config` text DEFAULT NULL,
  `name` varchar(100) NOT NULL,
  `country` varchar(5) NOT NULL,
  `domicilio` varchar(100) NOT NULL,
  `fechaNacimiento` date NOT NULL,
  `password` varchar(256) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `sensor`
--

CREATE TABLE `sensor` (
  `idSensor` int(8) NOT NULL,
  `idDispositivo` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `tipoDato` varchar(10) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `telefonos`
--

CREATE TABLE `telefonos` (
  `username` varchar(100) NOT NULL,
  `number` varchar(18) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `temperatura`
--

CREATE TABLE `temperatura` (
  `idSensor` int(8) NOT NULL,
  `modelo` varchar(50) NOT NULL,
  `idBiometrico` bigint(64) NOT NULL,
  `username` varchar(100) NOT NULL,
  `temperatura` float NOT NULL
) ;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `usuariocontacto`
--

CREATE TABLE `usuariocontacto` (
  `username` varchar(100) NOT NULL,
  `contact` varchar(100) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Índices para tablas volcadas
--

--
-- Indices de la tabla `antecedentes`
--
ALTER TABLE `antecedentes`
  ADD PRIMARY KEY (`username`,`descripcion`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `biometrico`
--
ALTER TABLE `biometrico`
  ADD PRIMARY KEY (`idSensor`,`modelo`,`idBiometrico`,`username`),
  ADD KEY `username` (`username`),
  ADD KEY `idSensor` (`idSensor`) USING BTREE,
  ADD KEY `modelo` (`modelo`),
  ADD KEY `idBiometrico` (`idBiometrico`);

--
-- Indices de la tabla `caidas`
--
ALTER TABLE `caidas`
  ADD PRIMARY KEY (`idSensor`,`modelo`,`idBiometrico`,`username`),
  ADD KEY `idSensor` (`idSensor`),
  ADD KEY `modelo` (`modelo`),
  ADD KEY `idBiometrico` (`idBiometrico`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `contacto`
--
ALTER TABLE `contacto`
  ADD PRIMARY KEY (`username`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `correos`
--
ALTER TABLE `correos`
  ADD PRIMARY KEY (`mail`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `dispositivo`
--
ALTER TABLE `dispositivo`
  ADD PRIMARY KEY (`idDispositivo`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `dispositivopersona`
--
ALTER TABLE `dispositivopersona`
  ADD PRIMARY KEY (`idDispositivo`,`username`,`tiempo`),
  ADD KEY `idDispositivo` (`idDispositivo`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `frecuenciascardiacas`
--
ALTER TABLE `frecuenciascardiacas`
  ADD PRIMARY KEY (`idSensor`,`modelo`,`idBiometrico`,`username`),
  ADD KEY `idSensor` (`idSensor`),
  ADD KEY `modelo` (`modelo`),
  ADD KEY `idBiometrico` (`idBiometrico`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `oximetria`
--
ALTER TABLE `oximetria`
  ADD PRIMARY KEY (`idSensor`,`modelo`,`idBiometrico`,`username`),
  ADD KEY `idSensor` (`idSensor`),
  ADD KEY `modelo` (`modelo`),
  ADD KEY `idBiometrico` (`idBiometrico`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `persona`
--
ALTER TABLE `persona`
  ADD PRIMARY KEY (`username`);

--
-- Indices de la tabla `sensor`
--
ALTER TABLE `sensor`
  ADD PRIMARY KEY (`idSensor`,`idDispositivo`,`modelo`),
  ADD KEY `idDispositivo` (`idDispositivo`),
  ADD KEY `idSensor` (`idSensor`),
  ADD KEY `modelo` (`modelo`);

--
-- Indices de la tabla `telefonos`
--
ALTER TABLE `telefonos`
  ADD PRIMARY KEY (`number`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `temperatura`
--
ALTER TABLE `temperatura`
  ADD PRIMARY KEY (`idSensor`,`modelo`,`idBiometrico`,`username`),
  ADD KEY `idSensor` (`idSensor`),
  ADD KEY `modelo` (`modelo`),
  ADD KEY `idBiometrico` (`idBiometrico`),
  ADD KEY `username` (`username`);

--
-- Indices de la tabla `usuariocontacto`
--
ALTER TABLE `usuariocontacto`
  ADD PRIMARY KEY (`username`,`contact`),
  ADD KEY `username` (`username`),
  ADD KEY `contact` (`contact`);

--
-- Restricciones para tablas volcadas
--

--
-- Filtros para la tabla `antecedentes`
--
ALTER TABLE `antecedentes`
  ADD CONSTRAINT `antecedentes_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `biometrico`
--
ALTER TABLE `biometrico`
  ADD CONSTRAINT `biometrico_ibfk_1` FOREIGN KEY (`idSensor`) REFERENCES `sensor` (`idSensor`),
  ADD CONSTRAINT `biometrico_ibfk_2` FOREIGN KEY (`modelo`) REFERENCES `sensor` (`modelo`),
  ADD CONSTRAINT `biometrico_ibfk_3` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `caidas`
--
ALTER TABLE `caidas`
  ADD CONSTRAINT `caidas_ibfk_1` FOREIGN KEY (`idSensor`) REFERENCES `biometrico` (`idSensor`),
  ADD CONSTRAINT `caidas_ibfk_2` FOREIGN KEY (`modelo`) REFERENCES `biometrico` (`modelo`),
  ADD CONSTRAINT `caidas_ibfk_3` FOREIGN KEY (`idBiometrico`) REFERENCES `biometrico` (`idBiometrico`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `caidas_ibfk_4` FOREIGN KEY (`username`) REFERENCES `biometrico` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `contacto`
--
ALTER TABLE `contacto`
  ADD CONSTRAINT `contacto_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `correos`
--
ALTER TABLE `correos`
  ADD CONSTRAINT `correos_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `dispositivo`
--
ALTER TABLE `dispositivo`
  ADD CONSTRAINT `dispositivo_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`);

--
-- Filtros para la tabla `dispositivopersona`
--
ALTER TABLE `dispositivopersona`
  ADD CONSTRAINT `dispositivopersona_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `dispositivopersona_ibfk_2` FOREIGN KEY (`idDispositivo`) REFERENCES `dispositivo` (`idDispositivo`);

--
-- Filtros para la tabla `frecuenciascardiacas`
--
ALTER TABLE `frecuenciascardiacas`
  ADD CONSTRAINT `frecuenciascardiacas_ibfk_1` FOREIGN KEY (`idSensor`) REFERENCES `biometrico` (`idSensor`),
  ADD CONSTRAINT `frecuenciascardiacas_ibfk_2` FOREIGN KEY (`modelo`) REFERENCES `biometrico` (`modelo`),
  ADD CONSTRAINT `frecuenciascardiacas_ibfk_3` FOREIGN KEY (`idBiometrico`) REFERENCES `biometrico` (`idBiometrico`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `frecuenciascardiacas_ibfk_4` FOREIGN KEY (`username`) REFERENCES `biometrico` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `oximetria`
--
ALTER TABLE `oximetria`
  ADD CONSTRAINT `oximetria_ibfk_1` FOREIGN KEY (`idSensor`) REFERENCES `biometrico` (`idSensor`),
  ADD CONSTRAINT `oximetria_ibfk_2` FOREIGN KEY (`modelo`) REFERENCES `biometrico` (`modelo`),
  ADD CONSTRAINT `oximetria_ibfk_3` FOREIGN KEY (`idBiometrico`) REFERENCES `biometrico` (`idBiometrico`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `oximetria_ibfk_4` FOREIGN KEY (`username`) REFERENCES `biometrico` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `sensor`
--
ALTER TABLE `sensor`
  ADD CONSTRAINT `sensor_ibfk_1` FOREIGN KEY (`idDispositivo`) REFERENCES `dispositivo` (`idDispositivo`);

--
-- Filtros para la tabla `telefonos`
--
ALTER TABLE `telefonos`
  ADD CONSTRAINT `telefonos_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `temperatura`
--
ALTER TABLE `temperatura`
  ADD CONSTRAINT `temperatura_ibfk_1` FOREIGN KEY (`idSensor`) REFERENCES `biometrico` (`idSensor`),
  ADD CONSTRAINT `temperatura_ibfk_2` FOREIGN KEY (`modelo`) REFERENCES `biometrico` (`modelo`),
  ADD CONSTRAINT `temperatura_ibfk_3` FOREIGN KEY (`idBiometrico`) REFERENCES `biometrico` (`idBiometrico`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `temperatura_ibfk_4` FOREIGN KEY (`username`) REFERENCES `biometrico` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `usuariocontacto`
--
ALTER TABLE `usuariocontacto`
  ADD CONSTRAINT `usuariocontacto_ibfk_1` FOREIGN KEY (`username`) REFERENCES `persona` (`username`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `usuariocontacto_ibfk_2` FOREIGN KEY (`contact`) REFERENCES `contacto` (`username`) ON DELETE CASCADE ON UPDATE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
