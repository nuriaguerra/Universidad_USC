package dao;

import db.Conexion;
import model.Edicion;

import java.sql.*;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para gestión de eventos y búsqueda de eventos/ediciones.
 *
 * Atomicidad: cada operación de escritura se ejecuta en una única transacción.
 * Concurrencia: SERIALIZABLE en inserciones para evitar duplicados simultáneos;
 *               READ_COMMITTED en consultas de solo lectura.
 */
public class EventoDAO {

    // =========================================================================
    // T4 – CREACIÓN DE NUEVO EVENTO
    // =========================================================================

    /**
     * Crea un nuevo evento. Devuelve el id generado.
     * Atomicidad: INSERT + asignación de categorías en una sola transacción.
     */
    public int crearEvento(String nombre, String descripcion, List<String> categorias)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            String sql = "INSERT INTO Evento (nombre, descripcion) VALUES (?, ?) RETURNING id";
            int idEvento = -1;
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nombre);
                ps.setString(2, descripcion);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next()) idEvento = rs.getInt(1);
                }
            }

            // Asociar categorías
            if (categorias != null) {
                for (String cat : categorias) {
                    asignarCategoria(con, idEvento, cat);
                }
            }

            Conexion.confirmar(con);
            return idEvento;
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // T7 – EDITAR EVENTO
    // =========================================================================

    /**
     * Modifica nombre y descripción de un evento existente.
     * Atomicidad: UPDATE atómico.
     * Concurrencia: SERIALIZABLE para evitar escrituras simultáneas inconsistentes.
     */
    public void editarEvento(int idEvento, String nombre, String descripcion)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            String sql = "UPDATE Evento SET nombre = ?, descripcion = ? WHERE id = ?";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nombre);
                ps.setString(2, descripcion);
                ps.setInt(3, idEvento);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Actualiza las categorías de un evento: elimina las existentes y añade las nuevas.
     */
    public void actualizarCategorias(int idEvento, List<String> categorias)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            String sqlDel = "DELETE FROM Pertenecer WHERE id_evento = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlDel)) {
                ps.setInt(1, idEvento);
                ps.executeUpdate();
            }
            for (String cat : categorias) {
                asignarCategoria(con, idEvento, cat);
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Borra un evento solo si no tiene ediciones.
     */
    public void borrarEvento(int idEvento) throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // Verificar que no tenga ediciones
            String sqlCheck = "SELECT COUNT(*) FROM Edicion WHERE id_evento = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCheck)) {
                ps.setInt(1, idEvento);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next() && rs.getInt(1) > 0) {
                        Conexion.cancelar(con);
                        throw new SQLException("No se puede borrar: el evento tiene ediciones.");
                    }
                }
            }

            String sql = "DELETE FROM Evento WHERE id = ?";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setInt(1, idEvento);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // T6 – CREACIÓN DE EDICIÓN
    // =========================================================================

    /**
     * Crea una nueva edición de un evento.
     * Verifica que el aforo no supere la capacidad del local y que no exista
     * ya una edición del mismo evento en esa fecha.
     *
     * Atomicidad: INSERT de edición + asignación de local + permisos del admin
     *             en una sola transacción.
     * Concurrencia: SERIALIZABLE para evitar dos ediciones en la misma fecha.
     */
    public void crearEdicion(int idEvento, Date fecha, int aforo,
                              int idLocal, String nifAdmin)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // Verificar capacidad del local
            String sqlCap = "SELECT capacidad FROM Local WHERE id = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCap)) {
                ps.setInt(1, idLocal);
                try (ResultSet rs = ps.executeQuery()) {
                    if (!rs.next()) throw new SQLException("Local no encontrado.");
                    int capacidad = rs.getInt("capacidad");
                    if (aforo > capacidad) {
                        throw new SQLException("El aforo (" + aforo +
                            ") supera la capacidad del local (" + capacidad + ").");
                    }
                }
            }

            // Insertar edición
            String sqlEd = "INSERT INTO Edicion (id_evento, fecha, aforo) VALUES (?, ?, ?)";
            try (PreparedStatement ps = con.prepareStatement(sqlEd)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fecha);
                ps.setInt(3, aforo);
                ps.executeUpdate();
            }

            // Asociar local
            String sqlLocal =
                "INSERT INTO Realizar_en (id_local, id_evento, fecha_edicion) VALUES (?, ?, ?)";
            try (PreparedStatement ps = con.prepareStatement(sqlLocal)) {
                ps.setInt(1, idLocal);
                ps.setInt(2, idEvento);
                ps.setDate(3, fecha);
                ps.executeUpdate();
            }

            // Asignar admin con todos los permisos
            String sqlAdm =
                "INSERT INTO Administrar (id_evento, fecha_edicion, NIF_Admin) VALUES (?, ?, ?)";
            try (PreparedStatement ps = con.prepareStatement(sqlAdm)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fecha);
                ps.setString(3, nifAdmin);
                ps.executeUpdate();
            }

            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Borra una edición solo si no se han vendido entradas.
     */
    public void borrarEdicion(int idEvento, Date fecha) throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            String sqlCheck =
                "SELECT COUNT(*) FROM Comprar_Entrada " +
                "WHERE id_evento = ? AND fecha_edicion = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCheck)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fecha);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next() && rs.getInt(1) > 0) {
                        throw new SQLException(
                            "No se puede borrar: ya se han vendido entradas para esta edición.");
                    }
                }
            }

            String sql = "DELETE FROM Edicion WHERE id_evento = ? AND fecha = ?";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fecha);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // T13 – BÚSQUEDA DE EVENTOS Y EDICIONES
    // =========================================================================

    /**
     * Búsqueda filtrada de ediciones. Todos los parámetros son opcionales (null = sin filtro).
     * Consulta compleja con JOINs múltiples y filtros dinámicos.
     *
     * Concurrencia: READ_COMMITTED (solo lectura).
     */
    public List<Edicion> buscarEdiciones(String nombreEvento, String categoria,
                                          String nombreArtista, Date fecha,
                                          java.math.BigDecimal precioMax)
            throws SQLException {

        StringBuilder sql = new StringBuilder(
            "SELECT DISTINCT e.id AS id_evento, e.nombre AS nombre_evento, " +
            "       ed.fecha, ed.aforo, l.direccion, " +
            "       ed.aforo - COUNT(ce.idCompra) OVER (PARTITION BY ed.id_evento, ed.fecha) AS disponible " +
            "FROM Evento e " +
            "JOIN Edicion ed ON e.id = ed.id_evento " +
            "LEFT JOIN Realizar_en re ON re.id_evento = ed.id_evento AND re.fecha_edicion = ed.fecha " +
            "LEFT JOIN Local l ON l.id = re.id_local " +
            "LEFT JOIN Comprar_Entrada ce ON ce.id_evento = ed.id_evento AND ce.fecha_edicion = ed.fecha " +
            "LEFT JOIN Pertenecer p ON p.id_evento = e.id " +
            "LEFT JOIN Actuar a ON a.id_evento = ed.id_evento AND a.fecha_edicion = ed.fecha " +
            "LEFT JOIN Artista ar ON ar.NIF = a.NIF_Artista " +
            "LEFT JOIN Entrada en ON TRUE " +
            "WHERE ed.fecha >= CURRENT_DATE "
        );

        List<Object> params = new ArrayList<>();

        if (nombreEvento != null && !nombreEvento.isBlank()) {
            sql.append("AND LOWER(e.nombre) LIKE LOWER(?) ");
            params.add("%" + nombreEvento + "%");
        }
        if (categoria != null && !categoria.isBlank()) {
            sql.append("AND p.categoria = ? ");
            params.add(categoria);
        }
        if (nombreArtista != null && !nombreArtista.isBlank()) {
            sql.append("AND LOWER(ar.nombre_artistico) LIKE LOWER(?) ");
            params.add("%" + nombreArtista + "%");
        }
        if (fecha != null) {
            sql.append("AND ed.fecha = ? ");
            params.add(fecha);
        }
        if (precioMax != null) {
            sql.append("AND en.precio <= ? ");
            params.add(precioMax);
        }

        sql.append("ORDER BY ed.fecha");

        List<Edicion> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql.toString())) {
                for (int i = 0; i < params.size(); i++) {
                    Object p = params.get(i);
                    if (p instanceof String)               ps.setString(i + 1, (String) p);
                    else if (p instanceof Date)            ps.setDate(i + 1, (Date) p);
                    else if (p instanceof java.math.BigDecimal) ps.setBigDecimal(i + 1, (java.math.BigDecimal) p);
                }
                try (ResultSet rs = ps.executeQuery()) {
                    while (rs.next()) {
                        Edicion ed = new Edicion();
                        ed.setIdEvento(rs.getInt("id_evento"));
                        ed.setNombreEvento(rs.getString("nombre_evento"));
                        ed.setFecha(rs.getDate("fecha"));
                        ed.setAforoDisponible(rs.getInt("disponible"));
                        ed.setDireccionLocal(rs.getString("direccion"));
                        lista.add(ed);
                    }
                }
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
        return lista;
    }

    /**
     * Devuelve todas las categorías registradas.
     */
    public List<String> obtenerCategorias() throws SQLException {
        String sql = "SELECT nombre FROM Categoria ORDER BY nombre";
        List<String> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql);
                 ResultSet rs = ps.executeQuery()) {
                while (rs.next()) lista.add(rs.getString("nombre"));
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
        return lista;
    }

    /**
     * Devuelve todos los locales registrados (id, nombre, capacidad).
     */
    public List<int[]> obtenerLocales() throws SQLException {
        String sql = "SELECT id, nombre, capacidad FROM Local ORDER BY nombre";
        List<int[]> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql);
                 ResultSet rs = ps.executeQuery()) {
                while (rs.next()) {
                    lista.add(new int[]{rs.getInt("id"), rs.getInt("capacidad")});
                }
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
        return lista;
    }

    // =========================================================================
    // AUXILIAR PRIVADO
    // =========================================================================

    private void asignarCategoria(Connection con, int idEvento, String categoria)
            throws SQLException {
        String sql = "INSERT INTO Pertenecer (id_evento, categoria) VALUES (?, ?) " +
                     "ON CONFLICT DO NOTHING";
        try (PreparedStatement ps = con.prepareStatement(sql)) {
            ps.setInt(1, idEvento);
            ps.setString(2, categoria);
            ps.executeUpdate();
        }
    }
}
