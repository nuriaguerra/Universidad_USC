 -- 1. Usuarios (Mezcla de Artistas, Clientes y Admins)
INSERT INTO Usuario (NIF, nombre, apellidos, correo, contrasena, activo) VALUES
('11111111A', 'Carlos', 'Ruiz Zafón', 'carlos.ruiz@mail.com', 'pass123', TRUE),
('22222222B', 'Elena', 'Anaya Gómez', 'elena.a@mail.com', 'pass456', TRUE),
('33333333C', 'Dua', 'Lipa', 'contact@dualipa.com', 'future_nostalgia', TRUE),
('44444444D', 'Quevedo', 'Pedro Domínguez', 'info@quevedo.es', 'columbia_2024', TRUE),
('55555555E', 'Sergio', 'Ramos García', 'sergio.admin@ticketnova.com', 'admin_pass_99', TRUE),
('66666666F', 'Lucía', 'Fernández Gil', 'lucia.f@mail.com', 'pass789', TRUE),
('77777777G', 'Bad', 'Bunny Benito', 'sanbenito@rimas.com', 'most_wanted_24', TRUE),
('88888888H', 'Aitana', 'Ocaña Morales', 'aitana@musica.es', 'alpha_tour', TRUE),
('99999999I', 'Ricardo', 'Darín Boatti', 'ricardo.d@mail.com', 'pass000', TRUE),
('10101010J', 'Admin', 'TicketNova Central', 'master@ticketnova.com', 'root_access_2026', TRUE);

-- 2. Teléfonos
INSERT INTO Telefono (NIF_Usuario, telefono) VALUES
('11111111A', '611000111'),
('22222222B', '622000222'),
('33333333C', '+447700900'),
('55555555E', '915006070'),
('66666666F', '666000666');

-- 3. Artistas
INSERT INTO Artista (NIF, nombre_artistico) VALUES
('33333333C', 'Dua Lipa'),
('44444444D', 'Quevedo'),
('77777777G', 'Bad Bunny'),
('88888888H', 'Aitana');

-- 4. Géneros de Artistas
INSERT INTO Genero_Artista (NIF_Artista, genero) VALUES
('33333333C', 'Pop'),
('33333333C', 'Disco'),
('44444444D', 'Reggaetón'),
('44444444D', 'Urbano'),
('77777777G', 'Trap'),
('77777777G', 'Reggaetón'),
('88888888H', 'Pop Rock');

-- 5. Clientes
INSERT INTO Cliente (NIF, puntos_fidelidad) VALUES
('11111111A', 500),
('22222222B', 120),
('66666666F', 340),
('99999999I', 15);

-- 6. Administradores
INSERT INTO Administrador (NIF, cod_admin) VALUES
('55555555E', 'ADMIN-MADRID-01'),
('10101010J', 'SUPERUSER-GLOBAL');

-- 7. Valoraciones de la App
INSERT INTO ValoracionApp (NIF_Usuario, fecha, comentario, calificacion) VALUES
('11111111A', '2026-01-10', 'Muy fluida, me encantan los puntos de fidelidad.', 5),
('66666666F', '2026-02-14', 'A veces el pago falla en el móvil.', 3),
('22222222B', '2026-03-01', 'La mejor para conciertos en España.', 5);

-- 8. Locales
INSERT INTO Local (nombre, direccion, telefono, capacidad) VALUES
('Estadio Santiago Bernabéu', 'Paseo de la Castellana, Madrid', '913984300', 81000),
('Estadi Olímpic Lluís Companys', 'Montjuïc, Barcelona', '934262089', 55000),
('Navarra Arena', 'Pamplona', '948220022', 11800),
('Auditorio Rocío Jurado', 'Isla de la Cartuja, Sevilla', '954460660', 8000);

-- 9. Eventos
INSERT INTO Evento (nombre, descripcion) VALUES
('Radical Optimism Tour', 'Gira europea de Dua Lipa.'),
('Donde quiero estar - Final Tour', 'Cierre de gira de Quevedo en estadios.'),
('Most Wanted Tour', 'El regreso de Bad Bunny a los escenarios europeos.'),
('Alpha Summer', 'Conciertos de verano de Aitana.');

-- 10. Ediciones de Eventos
INSERT INTO Edicion (id_evento, fecha, aforo) VALUES
(1, '2026-06-10', 60000), -- Dua Lipa Madrid
(1, '2026-06-12', 50000), -- Dua Lipa Barna
(2, '2026-07-20', 10000), -- Quevedo Sevilla
(3, '2026-09-05', 75000), -- Bad Bunny Madrid
(4, '2026-08-15', 11000); -- Aitana Pamplona

-- 11. Realizar_en (Locales y Ediciones)
INSERT INTO Realizar_en (id_local, id_evento, fecha_edicion) VALUES
(1, 1, '2026-06-10'),
(2, 1, '2026-06-12'),
(4, 2, '2026-07-20'),
(1, 3, '2026-09-05'),
(3, 4, '2026-08-15');

-- 12. Entradas (Diferentes niveles de precios)
INSERT INTO Entrada (precio, tipo) VALUES
(85.00, 'Pista General'),
(150.00, 'VIP Golden Circle'),
(45.00, 'Grada Alta'),
(250.00, 'Palco Business');

-- 13. Comprar_Entrada (Simulación de ventas)
INSERT INTO Comprar_Entrada (id_entrada, id_evento, fecha_edicion, NIF_cliente, fechaCompra) VALUES
(2, 1, '2026-06-10', '11111111A', '2026-01-15'),
(1, 3, '2026-09-05', '66666666F', '2026-02-02'),
(3, 4, '2026-08-15', '22222222B', '2026-03-10'),
(4, 1, '2026-06-12', '99999999I', '2026-03-20');

-- 14. Patrocinadores
INSERT INTO Patrocinador (cif_empresa, nombre_empresa) VALUES
('E12345678', 'Coca-Cola España'),
('E87654321', 'Banco Santander'),
('E55555555', 'Adidas');

-- 15. Patrocinar
INSERT INTO Patrocinar (cif_empresaPatrocinador, id_evento, fecha, importe) VALUES
('E12345678', 1, '2026-06-10', 120000.00),
('E87654321', 3, '2026-09-05', 250000.00),
('E55555555', 4, '2026-08-15', 40000.00);

-- 16. Categorías
INSERT INTO Categoria (nombre, descripcion) VALUES
('Pop Internacional', 'Artistas extranjeros de primer nivel.'),
('Urbano Latino', 'Trap, reggaetón y derivados.'),
('Gira Nacional', 'Artistas españoles en ruta.');

-- 17. Pertenecer
INSERT INTO Pertenecer (id_evento, nombre_categoria) VALUES
(1, 'Pop Internacional'),
(2, 'Urbano Latino'),
(3, 'Urbano Latino'),
(4, 'Gira Nacional');

-- 18. Actuar
INSERT INTO Actuar (NIF_Artista, id_evento, fecha) VALUES
('33333333C', 1, '2026-06-10'),
('33333333C', 1, '2026-06-12'),
('44444444D', 2, '2026-07-20'),
('77777777G', 3, '2026-09-05'),
('88888888H', 4, '2026-08-15');

-- 19. Administrar y Permisos
INSERT INTO Administrar (id_evento, fecha, NIF_Admin) VALUES
(1, '2026-06-10', '55555555E'),
(3, '2026-09-05', '10101010J');

INSERT INTO Permisos_administrador (id_evento, fecha, NIF_Admin, permiso) VALUES
(1, '2026-06-10', '55555555E', 'CONTROL_ACCESO'),
(3, '2026-09-05', '10101010J', 'TOTAL_MANAGER');

-- 20. Listas de Espera
INSERT INTO Lista_Espera (id_evento, fecha_edicion) VALUES
(1, '2026-06-10'), -- Para el de Dua Lipa Madrid (Sold Out imaginario)
(3, '2026-09-05'); -- Para Bad Bunny

INSERT INTO Inscribirse (NIF_Cliente, id_listaEspera, fecha) VALUES
('22222222B', 1, '2026-04-01'),
('99999999I', 2, '2026-04-05');

-- 21. Merchandising
INSERT INTO Merchandising (referencia, nombre, tipo, precio) VALUES
('MER-DL-01', 'Camiseta Radical Optimism', 'Ropa', 40.00),
('MER-DL-02', 'Tote Bag Dua Lipa', 'Accesorio', 20.00),
('MER-BB-01', 'Gorra Most Wanted', 'Accesorio', 30.00),
('MER-AI-01', 'Sudadera Alpha Tour', 'Ropa', 55.00);

-- 22. Comprar_Merch
INSERT INTO Comprar_Merch (NIF_Cliente, referencia_Merch) VALUES
('11111111A', 'MER-DL-01'),
('11111111A', 'MER-DL-02'),
('66666666F', 'MER-BB-01');

-- 23. Tener_Merch
INSERT INTO Tener_Merch (NIF_Artista, referencia_merch) VALUES
('33333333C', 'MER-DL-01'),
('33333333C', 'MER-DL-02'),
('77777777G', 'MER-BB-01'),
('88888888H', 'MER-AI-01');