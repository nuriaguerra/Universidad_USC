/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package dao;

import db.Conexion;
import model.*;

import java.math.BigDecimal;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;
 
/**
 * DAO que implementa todas las operaciones de base de datos relacionadas con
 * la compra de entradas (transacción 3.14) y la lista de espera (transacción 3.15).
 *
 * Cada método gestiona su propia transacción (BEGIN / COMMIT / ROLLBACK).
 * Se usa nivel de aislamiento SERIALIZABLE en las operaciones críticas de
 * compra para evitar que varios usuarios compren más entradas de las disponibles.
 */

/**
 *
 * @author alumnogreibd
 */
public class EntradaDAO {
    
       // =========================================================================
    // 1. CONSULTAS DE APOYO (READ-ONLY)
    // =========================================================================
 
    /**
     * Devuelve todas las ediciones futuras con su aforo disponible calculado.
     * Consulta compleja: JOIN de Evento, Edicion, Realizar_en, Local y
     * subquery para contar entradas vendidas.
     */
    public List<Edicion> buscarEdicionesDisponibles() throws SQLException {
        String sql =
            "SELECT e.id AS id_evento, e.nombre AS nombre_evento, " +
            "       ed.fecha, ed.aforo, l.direccion, " +
            "       ed.aforo - COUNT(ce.idCompra) AS disponible " +
            "FROM Evento e " +
            "JOIN Edicion ed ON e.id = ed.id_evento " +
            "LEFT JOIN Realizar_en re ON re.id_evento = ed.id_evento AND re.fecha_edicion = ed.fecha " +
            "LEFT JOIN Local l ON l.id = re.id_local " +
            "LEFT JOIN Comprar_Entrada ce ON ce.id_evento = ed.id_evento AND ce.fecha_edicion = ed.fecha " +
            "WHERE ed.fecha >= CURRENT_DATE " +
            "GROUP BY e.id, e.nombre, ed.fecha, ed.aforo, l.direccion " +
            "HAVING ed.aforo - COUNT(ce.idCompra) > 0 " +
            "ORDER BY ed.fecha";
 
        List<Edicion> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql);
                 ResultSet rs = ps.executeQuery()) {
                while (rs.next()) {
                    Edicion ed = new Edicion();
                    ed.setIdEvento(rs.getInt("id_evento"));
                    ed.setNombreEvento(rs.getString("nombre_evento"));
                    ed.setFecha(rs.getDate("fecha"));
                    ed.setAforo(rs.getInt("aforo"));
                    ed.setDireccionLocal(rs.getString("direccion"));
                    ed.setAforoDisponible(rs.getInt("disponible"));
                    lista.add(ed);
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
     * Devuelve los tipos de entrada disponibles para una edición concreta.
     */
    public List<Entrada> buscarTiposEntrada() throws SQLException {
        // En el modelo, Entrada es una tabla independiente con los tipos y precios.
        // Devolvemos todos los tipos disponibles.
        String sql = "SELECT id, precio, tipo FROM Entrada ORDER BY precio";
        List<Entrada> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql);
                 ResultSet rs = ps.executeQuery()) {
                while (rs.next()) {
                    Entrada en = new Entrada(
                        rs.getInt("id"),
                        rs.getBigDecimal("precio"),
                        rs.getString("tipo")
                    );
                    lista.add(en);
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
     * Calcula el aforo disponible actual de una edición.
     * Consulta compleja: aforo total menos entradas ya vendidas.
     */
    public int obtenerAforoDisponible(int idEvento, Date fechaEdicion) throws SQLException {
        String sql =
            "SELECT ed.aforo - COUNT(ce.idCompra) AS disponible " +
            "FROM Edicion ed " +
            "LEFT JOIN Comprar_Entrada ce " +
            "       ON ce.id_evento = ed.id_evento AND ce.fecha_edicion = ed.fecha " +
            "WHERE ed.id_evento = ? AND ed.fecha = ? " +
            "GROUP BY ed.aforo";
 
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fechaEdicion);
                try (ResultSet rs = ps.executeQuery()) {
                    int disponible = rs.next() ? rs.getInt("disponible") : 0;
                    Conexion.confirmar(con);
                    return disponible;
                }
            }
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
 
    // =========================================================================
    // 2. LISTA DE ESPERA (Transacción 3.15)
    // =========================================================================
 
    /**
     * Obtiene o crea la lista de espera de una edición y registra al cliente en ella.
     * Devuelve la posición en la cola.
     *
     * Atomicidad: todo en una sola transacción.
     * Concurrencia: SERIALIZABLE para garantizar el orden de llegada.
     */
    public int inscribirseEnListaEspera(int idEvento, Date fechaEdicion, String nifCliente)
            throws SQLException {
 
        Connection con = null;
        try {
            con = Conexion.getConexion();
            // SERIALIZABLE: garantiza que la posición en la cola sea correcta
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);
 
            // 1. Obtener o crear la lista de espera de esta edición
            int idLista = obtenerOCrearListaEspera(con, idEvento, fechaEdicion);
 
            // 2. Inscribir al cliente si no está ya inscrito
            String sqlCheck =
                "SELECT 1 FROM Inscribirse " +
                "WHERE NIF_Cliente = ? AND id_listaEspera = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCheck)) {
                ps.setString(1, nifCliente);
                ps.setInt(2, idLista);
                try (ResultSet rs = ps.executeQuery()) {
                    if (!rs.next()) {
                        // No estaba inscrito: insertar
                        String sqlIns =
                            "INSERT INTO Inscribirse (NIF_Cliente, id_listaEspera, fecha) " +
                            "VALUES (?, ?, CURRENT_DATE)";
                        try (PreparedStatement psIns = con.prepareStatement(sqlIns)) {
                            psIns.setString(1, nifCliente);
                            psIns.setInt(2, idLista);
                            psIns.executeUpdate();
                        }
                    }
                }
            }
 
            // 3. Calcular posición en la cola (cuántos clientes se inscribieron antes)
            String sqlPos =
                "SELECT COUNT(*) AS posicion " +
                "FROM Inscribirse " +
                "WHERE id_listaEspera = ? " +
                "  AND fecha <= (SELECT fecha FROM Inscribirse " +
                "                WHERE NIF_Cliente = ? AND id_listaEspera = ?)";
            int posicion = 1;
            try (PreparedStatement ps = con.prepareStatement(sqlPos)) {
                ps.setInt(1, idLista);
                ps.setString(2, nifCliente);
                ps.setInt(3, idLista);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next()) posicion = rs.getInt("posicion");
                }
            }
 
            Conexion.confirmar(con);
            return posicion;
 
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
 
    /**
     * Devuelve el id de la lista de espera de una edición.
     * Si no existe, la crea. Uso interno.
     */
    private int obtenerOCrearListaEspera(Connection con, int idEvento, Date fechaEdicion)
            throws SQLException {
 
        String sqlBuscar =
            "SELECT id FROM Lista_Espera " +
            "WHERE id_evento = ? AND fecha_edicion = ?";
        try (PreparedStatement ps = con.prepareStatement(sqlBuscar)) {
            ps.setInt(1, idEvento);
            ps.setDate(2, fechaEdicion);
            try (ResultSet rs = ps.executeQuery()) {
                if (rs.next()) return rs.getInt("id");
            }
        }
        // No existe: crearla
        String sqlCrear =
            "INSERT INTO Lista_Espera (fechaCreacion, id_evento, fecha_edicion) " +
            "VALUES (CURRENT_DATE, ?, ?) RETURNING id";
        try (PreparedStatement ps = con.prepareStatement(sqlCrear)) {
            ps.setInt(1, idEvento);
            ps.setDate(2, fechaEdicion);
            try (ResultSet rs = ps.executeQuery()) {
                if (rs.next()) return rs.getInt("id");
            }
        }
        throw new SQLException("No se pudo crear la lista de espera.");
    }
 
    /**
     * Elimina la inscripción del cliente de la lista de espera (cuando cancela o completa).
     */
    public void salirDeListaEspera(int idEvento, Date fechaEdicion, String nifCliente)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
 
            String sql =
                "DELETE FROM Inscribirse " +
                "WHERE NIF_Cliente = ? " +
                "  AND id_listaEspera = (SELECT id FROM Lista_Espera " +
                "                        WHERE id_evento = ? AND fecha_edicion = ?)";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nifCliente);
                ps.setInt(2, idEvento);
                ps.setDate(3, fechaEdicion);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
 
    /**
     * Consulta la posición actual del cliente en la lista de espera.
     * Consulta compleja con subquery correlacionada.
     */
    public int consultarPosicionEnCola(int idEvento, Date fechaEdicion, String nifCliente)
            throws SQLException {
        String sql =
            "SELECT COUNT(*) AS posicion " +
            "FROM Inscribirse i " +
            "JOIN Lista_Espera le ON le.id = i.id_listaEspera " +
            "WHERE le.id_evento = ? AND le.fecha_edicion = ? " +
            "  AND i.fecha <= (SELECT fecha FROM Inscribirse i2 " +
            "                  JOIN Lista_Espera le2 ON le2.id = i2.id_listaEspera " +
            "                  WHERE i2.NIF_Cliente = ? " +
            "                    AND le2.id_evento = ? AND le2.fecha_edicion = ?)";
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fechaEdicion);
                ps.setString(3, nifCliente);
                ps.setInt(4, idEvento);
                ps.setDate(5, fechaEdicion);
                try (ResultSet rs = ps.executeQuery()) {
                    int pos = rs.next() ? rs.getInt("posicion") : 0;
                    Conexion.confirmar(con);
                    return pos;
                }
            }
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
 
    // =========================================================================
    // 3. COMPRA DE ENTRADAS (Transacción 3.14)
    // =========================================================================
 
    /**
     * Realiza la compra de N entradas para una edición concreta.
     *
     * Atomicidad: todas las inserciones (una por entrada) se hacen en una
     *             sola transacción. Si alguna falla, se hace rollback de todas.
     * Concurrencia: SERIALIZABLE para impedir que varios usuarios simultáneos
     *               superen el aforo disponible.
     *
     * @return Lista de idCompra generados (uno por entrada comprada).
     * @throws SQLException con mensaje descriptivo si no hay aforo suficiente.
     */
    public List<Integer> comprarEntradas(int idEvento, Date fechaEdicion,
                                         String nifCliente, int idEntrada,
                                         int cantidad) throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            // SERIALIZABLE: garantiza que el aforo no se sobrepase con compras simultáneas
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);
 
            // 1. Verificar aforo disponible con bloqueo (FOR UPDATE en la edición)
            String sqlAforo =
                "SELECT ed.aforo - COUNT(ce.idCompra) AS disponible " +
                "FROM Edicion ed " +
                "LEFT JOIN Comprar_Entrada ce " +
                "       ON ce.id_evento = ed.id_evento AND ce.fecha_edicion = ed.fecha " +
                "WHERE ed.id_evento = ? AND ed.fecha = ? " +
                "GROUP BY ed.aforo " +
                "FOR UPDATE OF ed";   // bloqueo pesimista sobre la edición
            int disponible = 0;
            try (PreparedStatement ps = con.prepareStatement(sqlAforo)) {
                ps.setInt(1, idEvento);
                ps.setDate(2, fechaEdicion);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next()) disponible = rs.getInt("disponible");
                }
            }
            if (disponible < cantidad) {
                Conexion.cancelar(con);
                throw new SQLException(
                    "No hay suficientes plazas. Disponibles: " + disponible +
                    ", solicitadas: " + cantidad);
            }
 
            // 2. Verificar que la entrada y la edición existen
            String sqlCheckEntrada = "SELECT 1 FROM Entrada WHERE id = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCheckEntrada)) {
                ps.setInt(1, idEntrada);
                try (ResultSet rs = ps.executeQuery()) {
                    if (!rs.next()) {
                        Conexion.cancelar(con);
                        throw new SQLException("El tipo de entrada no existe.");
                    }
                }
            }
 
            // 3. Insertar una fila en Comprar_Entrada por cada entrada comprada
            String sqlInsert =
                "INSERT INTO Comprar_Entrada " +
                "  (id_entrada, id_evento, fecha_edicion, NIF_cliente, fechaCompra) " +
                "VALUES (?, ?, ?, ?, CURRENT_DATE) " +
                "RETURNING idCompra";
 
            List<Integer> ids = new ArrayList<>();
            try (PreparedStatement ps = con.prepareStatement(sqlInsert)) {
                for (int i = 0; i < cantidad; i++) {
                    ps.setInt(1, idEntrada);
                    ps.setInt(2, idEvento);
                    ps.setDate(3, fechaEdicion);
                    ps.setString(4, nifCliente);
                    try (ResultSet rs = ps.executeQuery()) {
                        if (rs.next()) ids.add(rs.getInt("idCompra"));
                    }
                }
            }
 
            // 4. Confirmar toda la transacción atómica
            Conexion.confirmar(con);
            return ids;
 
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
 
    /**
     * Obtiene el historial de compras de un cliente.
     * Consulta compleja con varios JOINs.
     */
    public List<CompraEntrada> historialComprasCliente(String nifCliente) throws SQLException {
        String sql =
            "SELECT ce.idCompra, ce.id_entrada, ce.id_evento, " +
            "       ce.fecha_edicion, ce.NIF_cliente, ce.fechaCompra, " +
            "       e.nombre AS nombre_evento, en.tipo, en.precio " +
            "FROM Comprar_Entrada ce " +
            "JOIN Evento e ON e.id = ce.id_evento " +
            "JOIN Entrada en ON en.id = ce.id_entrada " +
            "WHERE ce.NIF_cliente = ? " +
            "ORDER BY ce.fechaCompra DESC";
 
        List<CompraEntrada> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nifCliente);
                try (ResultSet rs = ps.executeQuery()) {
                    while (rs.next()) {
                        CompraEntrada c = new CompraEntrada();
                        c.setIdCompra(rs.getInt("idCompra"));
                        c.setIdEntrada(rs.getInt("id_entrada"));
                        c.setIdEvento(rs.getInt("id_evento"));
                        c.setFechaEdicion(rs.getDate("fecha_edicion"));
                        c.setNifCliente(rs.getString("NIF_cliente"));
                        c.setFechaCompra(rs.getDate("fechaCompra"));
                        lista.add(c);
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
     * Verifica que el usuario existe, está activo y es Cliente.
     * Se usa antes de permitir la compra.
     */
    public boolean verificarCliente(String nif) throws SQLException {
        String sql =
            "SELECT 1 FROM Cliente c " +
            "JOIN Usuario u ON u.NIF = c.NIF " +
            "WHERE c.NIF = ? AND u.activo = TRUE";
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nif);
                try (ResultSet rs = ps.executeQuery()) {
                    boolean ok = rs.next();
                    Conexion.confirmar(con);
                    return ok;
                }
            }
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }
    
}
