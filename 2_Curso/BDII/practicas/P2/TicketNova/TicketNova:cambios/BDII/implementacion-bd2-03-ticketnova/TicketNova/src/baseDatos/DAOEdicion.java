/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;
import aplicacion.Edicion;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;

public class DAOEdicion extends AbstractDAO {

    public DAOEdicion(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    //Insertar Edicion
    public void insertar(Edicion edicion, int idLocal, String nifAdmin) {

        Connection con = this.getConexion();
        PreparedStatement ps = null;

        try {
            if (!verificarCapacidadLocal(idLocal, edicion.getAforo())) {
                throw new SQLException("El aforo supera la capacidad del local.");
            }

            if (buscarPorId(edicion.getIdEvento(), edicion.getFecha()) != null) {
                throw new SQLException("Ya existe una edición en esa fecha.");
            }

            con.setAutoCommit(false);

            ps = con.prepareStatement(
                "INSERT INTO Edicion (id_evento, fecha, aforo) VALUES (?, ?, ?)"
            );
            ps.setInt(1, edicion.getIdEvento());
            ps.setDate(2, edicion.getFecha());
            ps.setInt(3, edicion.getAforo());
            ps.executeUpdate();
            ps.close();

            ps = con.prepareStatement(
                "INSERT INTO Realizar_en (id_local, id_evento, fecha_edicion) VALUES (?, ?, ?)"
            );
            ps.setInt(1, idLocal);
            ps.setInt(2, edicion.getIdEvento());
            ps.setDate(3, edicion.getFecha());
            ps.executeUpdate();
            ps.close();

            ps = con.prepareStatement(
                "INSERT INTO Administrar (id_evento, fecha, NIF_Admin) VALUES (?, ?, ?)"
            );
            ps.setInt(1, edicion.getIdEvento());
            ps.setDate(2, edicion.getFecha());
            ps.setString(3, nifAdmin);
            ps.executeUpdate();

            con.commit();

        } catch (SQLException e) {
            try {
                if (con != null) con.rollback();
            } catch (SQLException ex) {
                System.out.println("Error en rollback");
            }

            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());

        } finally {
            try {
                if (con != null) con.setAutoCommit(true);
            } catch (SQLException e) {
                System.out.println("Error al restaurar autocommit");
            }

            try { ps.close(); } catch (SQLException e) {
                System.out.println("Imposible cerrar cursores");
            }
        }
    }

    // ─────────────────────────────────────────────
    // BUSCAR POR EVENTO
    // ─────────────────────────────────────────────
    public List<Edicion> buscarPorEvento(int idEvento) {

        List<Edicion> lista = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement ps = null;
        ResultSet rs = null;

        try {
            ps = con.prepareStatement(
                "SELECT e.id_evento, e.fecha, e.aforo, " +
                "l.id AS id_local, l.nombre AS nombre_local " +
                "FROM Edicion e " +
                "LEFT JOIN Realizar_en re ON re.id_evento = e.id_evento AND re.fecha_edicion = e.fecha " +
                "LEFT JOIN Local l ON l.id = re.id_local " +
                "WHERE e.id_evento = ? " +
                "ORDER BY e.fecha"
            );

            ps.setInt(1, idEvento);
            rs = ps.executeQuery();

            while (rs.next()) {
                Edicion ed = new Edicion();
                ed.setIdEvento(rs.getInt("id_evento"));
                ed.setFecha(rs.getDate("fecha"));
                ed.setAforo(rs.getInt("aforo"));
                ed.setIdLocal(rs.getInt("id_local"));
                ed.setNombreLocal(rs.getString("nombre_local"));
                lista.add(ed);
            }

        } catch (SQLException e) {
            System.out.println(e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { rs.close(); } catch (SQLException e) {}
            try { ps.close(); } catch (SQLException e) {}
        }

        return lista;
    }

    // ─────────────────────────────────────────────
    // BUSCAR POR ID
    // ─────────────────────────────────────────────
    public Edicion buscarPorId(int idEvento, Date fecha) {

        Connection con = this.getConexion();
        PreparedStatement ps = null;
        ResultSet rs = null;
        Edicion ed = null;

        try {
            ps = con.prepareStatement(
                "SELECT e.id_evento, e.fecha, e.aforo, ev.nombre AS nombre_evento, " +
                "l.id AS id_local, l.nombre AS nombre_local " +
                "FROM Edicion e " +
                "JOIN Evento ev ON ev.id = e.id_evento " +
                "LEFT JOIN Realizar_en re ON re.id_evento = e.id_evento AND re.fecha_edicion = e.fecha " +
                "LEFT JOIN Local l ON l.id = re.id_local " +
                "WHERE e.id_evento = ? AND e.fecha = ?"
            );

            ps.setInt(1, idEvento);
            ps.setDate(2, fecha);
            rs = ps.executeQuery();

            if (rs.next()) {
                ed = new Edicion();
                ed.setIdEvento(rs.getInt("id_evento"));
                ed.setFecha(rs.getDate("fecha"));
                ed.setAforo(rs.getInt("aforo"));
                ed.setNombreEvento(rs.getString("nombre_evento"));
                ed.setIdLocal(rs.getInt("id_local"));
                ed.setNombreLocal(rs.getString("nombre_local"));
            }

        } catch (SQLException e) {
            System.out.println(e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { rs.close(); } catch (SQLException e) {}
            try { ps.close(); } catch (SQLException e) {}
        }

        return ed;
    }

    // ─────────────────────────────────────────────
    // VERIFICAR CAPACIDAD
    // ─────────────────────────────────────────────
    public boolean verificarCapacidadLocal(int idLocal, int aforo) {

        Connection con = this.getConexion();
        PreparedStatement ps = null;
        ResultSet rs = null;

        try {
            ps = con.prepareStatement(
                "SELECT capacidad FROM Local WHERE id = ?"
            );

            ps.setInt(1, idLocal);
            rs = ps.executeQuery();

            if (rs.next()) {
                return aforo <= rs.getInt("capacidad");
            }

        } catch (SQLException e) {
            System.out.println(e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { rs.close(); } catch (SQLException e) {}
            try { ps.close(); } catch (SQLException e) {}
        }

        return false;
    }
    
    // Buscar ediciones con filtros complejos (Transacción T13 - consulta compleja)
    public java.util.List<Edicion> buscarEdicionesConFiltros(
            String nombreEvento, String categoria,
            String nombreArtista, java.sql.Date fecha,
            java.math.BigDecimal precioMax) {

        java.util.List<Edicion> lista = new java.util.ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // Consulta compleja con múltiples JOINs y filtros opcionales
            StringBuilder sql = new StringBuilder(
                "SELECT DISTINCT ev.nombre AS nombre_evento, ed.id_evento, ed.fecha, " +
                "ed.aforo, l.direccion AS dir_local, l.nombre AS nombre_local, l.id AS id_local, " +
                "(ed.aforo - COUNT(ce.idCompra) OVER (PARTITION BY ed.id_evento, ed.fecha)) AS disponible " +
                "FROM Edicion ed " +
                "JOIN Evento ev ON ev.id = ed.id_evento " +
                "LEFT JOIN Realizar_en re ON re.id_evento = ed.id_evento AND re.fecha_edicion = ed.fecha " +
                "LEFT JOIN Local l ON l.id = re.id_local " +
                "LEFT JOIN Pertenecer p ON p.id_evento = ev.id " +
                "LEFT JOIN Actuar ac ON ac.id_evento = ed.id_evento AND ac.fecha = ed.fecha " +
                "LEFT JOIN Artista ar ON ar.NIF = ac.NIF_Artista " +
                "LEFT JOIN Comprar_Entrada ce ON ce.id_evento = ed.id_evento AND ce.fecha_edicion = ed.fecha " +
                "WHERE 1=1"
            );

            if (nombreEvento != null && !nombreEvento.isBlank())
                sql.append(" AND LOWER(ev.nombre) LIKE LOWER(?)");
            if (categoria != null && !categoria.isBlank())
                sql.append(" AND p.nombre_categoria = ?");
            if (nombreArtista != null && !nombreArtista.isBlank())
                sql.append(" AND LOWER(ar.nombre_artistico) LIKE LOWER(?)");
            if (fecha != null)
                sql.append(" AND ed.fecha = ?");

            sql.append(" GROUP BY ev.nombre, ed.id_evento, ed.fecha, ed.aforo, " +
                       "l.direccion, l.nombre, l.id ORDER BY ed.fecha");

            stm = con.prepareStatement(sql.toString());
            int idx = 1;
            if (nombreEvento != null && !nombreEvento.isBlank())
                stm.setString(idx++, "%" + nombreEvento + "%");
            if (categoria != null && !categoria.isBlank())
                stm.setString(idx++, categoria);
            if (nombreArtista != null && !nombreArtista.isBlank())
                stm.setString(idx++, "%" + nombreArtista + "%");
            if (fecha != null)
                stm.setDate(idx++, fecha);

            rs = stm.executeQuery();
            while (rs.next()) {
                Edicion ed = new Edicion();
                ed.setNombreEvento(rs.getString("nombre_evento"));
                ed.setIdEvento(rs.getInt("id_evento"));
                ed.setFecha(rs.getDate("fecha"));
                ed.setAforo(rs.getInt("aforo"));
                ed.setDireccionLocal(rs.getString("dir_local"));
                ed.setNombreLocal(rs.getString("nombre_local"));
                ed.setIdLocal(rs.getInt("id_local"));
                ed.setAforoDisponible(rs.getInt("disponible"));
                lista.add(ed);
            }

        } catch (SQLException e) {
            System.out.println("Error en buscarEdicionesConFiltros: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
        }

        return lista;
    }
    
    //Actualizar el aforo de una edición existente
    // Primero verifica que el nuevo aforo no supera la capacidad del local
    public void actualizarAforo(int idEvento, java.sql.Date fecha,
                                 int nuevoAforo, int idLocal) {
        // Verificación previa de capacidad
        if (!verificarCapacidadLocal(idLocal, nuevoAforo)) {
            this.getFachadaAplicacion().muestraExcepcion(
                "El nuevo aforo supera la capacidad del local.");
            return;
        }

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {
            stm = con.prepareStatement(
                "UPDATE Edicion SET aforo = ? WHERE id_evento = ? AND fecha = ?"
            );
            stm.setInt(1, nuevoAforo);
            stm.setInt(2, idEvento);
            stm.setDate(3, fecha);
            stm.executeUpdate();

        } catch (SQLException e) {
            System.out.println("Error actualizando aforo: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Contar entradas vendidas de una edición
    public int contarEntradasVendidas(int idEvento, java.sql.Date fecha) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            stm = con.prepareStatement(
                "SELECT COUNT(*) FROM Comprar_Entrada " +
                "WHERE id_evento = ? AND fecha_edicion = ?"
            );
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            rs = stm.executeQuery();
            if (rs.next()) return rs.getInt(1);

        } catch (SQLException e) {
            System.out.println("Error contando entradas: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return 0;
    }

    //Eliminar edición solo si no tiene entradas vendidas
    public boolean eliminarSiNoTieneEntradas(int idEvento, java.sql.Date fecha) {
        int vendidas = contarEntradasVendidas(idEvento, fecha);
        if (vendidas > 0) {
            this.getFachadaAplicacion().muestraExcepcion(
                "No se puede eliminar: ya hay " + vendidas + " entradas vendidas.");
            return false;
        }

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {
            stm = con.prepareStatement(
                "DELETE FROM Edicion WHERE id_evento = ? AND fecha = ?"
            );
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            stm.executeUpdate();
            return true;

        } catch (SQLException e) {
            System.out.println("Error borrando edición: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
            return false;
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Borrar edición por fecha (usado desde PantallaGestionEvento)
    public void borrarEdicion(int idEvento, java.sql.Date fecha) {
        if (!eliminarSiNoTieneEntradas(idEvento, fecha)) {
            // El mensaje de error ya lo muestra eliminarSiNoTieneEntradas
            return;
        }
        // Si llega aquí, la edición fue borrada correctamente
    }

    //Inscribirse en lista de espera (para PantallaListaEspera)
    public int inscribirseEnListaEspera(int idEvento, java.sql.Date fecha,
                                         String nifCliente) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // Buscar si ya existe lista de espera para esta edición
            stm = con.prepareStatement(
                "SELECT id FROM Lista_Espera WHERE id_evento = ? AND fecha_edicion = ?"
            );
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            rs = stm.executeQuery();

            int idLista;
            if (rs.next()) {
                idLista = rs.getInt("id");
                stm.close();
            } else {
                stm.close();
                // Crear la lista de espera si no existe
                stm = con.prepareStatement(
                    "INSERT INTO Lista_Espera (fechaCreacion, id_evento, fecha_edicion) " +
                    "VALUES (CURRENT_DATE, ?, ?) RETURNING id"
                );
                stm.setInt(1, idEvento);
                stm.setDate(2, fecha);
                rs = stm.executeQuery();
                rs.next();
                idLista = rs.getInt("id");
                stm.close();
            }

            // Inscribir al cliente en la lista
            stm = con.prepareStatement(
                "INSERT INTO Inscribirse (NIF_Cliente, id_listaEspera, fecha) " +
                "VALUES (?, ?, CURRENT_DATE) ON CONFLICT DO NOTHING"
            );
            stm.setString(1, nifCliente);
            stm.setInt(2, idLista);
            stm.executeUpdate();

            // Calcular posición actual del cliente en la cola
            return consultarPosicionEnCola(idEvento, fecha, nifCliente);

        } catch (SQLException e) {
            System.out.println("Error inscribiendo en lista de espera: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
            return -1;
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Consultar posición en la cola de espera
    public int consultarPosicionEnCola(int idEvento, java.sql.Date fecha,
                                        String nifCliente) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // Contamos cuántos clientes se inscribieron ANTES que este
            stm = con.prepareStatement(
                "SELECT COUNT(*) + 1 AS posicion " +
                "FROM Inscribirse i " +
                "JOIN Lista_Espera le ON le.id = i.id_listaEspera " +
                "WHERE le.id_evento = ? AND le.fecha_edicion = ? " +
                "AND i.fecha < (SELECT fecha FROM Inscribirse i2 " +
                "               JOIN Lista_Espera le2 ON le2.id = i2.id_listaEspera " +
                "               WHERE le2.id_evento = ? AND le2.fecha_edicion = ? " +
                "               AND i2.NIF_Cliente = ?)"
            );
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            stm.setInt(3, idEvento);
            stm.setDate(4, fecha);
            stm.setString(5, nifCliente);
            rs = stm.executeQuery();
            if (rs.next()) return rs.getInt("posicion");

        } catch (SQLException e) {
            System.out.println("Error consultando posición: " + e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return 1;
    }
}