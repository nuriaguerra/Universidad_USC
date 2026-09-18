package dao;

import db.Conexion;
import model.Merchandasing;

import java.math.BigDecimal;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para gestión y compra de merchandising (T12 y T17).
 *
 * Atomicidad: la compra (descuento de stock + registro) es una sola transacción.
 * Concurrencia: SERIALIZABLE en compra/actualización de stock para evitar
 *               inconsistencias cuando varios clientes compran simultáneamente.
 */
public class MerchandasingDAO {

    // =========================================================================
    // T12 – ACTUALIZACIÓN DE STOCK
    // =========================================================================

    /**
     * Si el producto existe (por referencia), incrementa su stock.
     * Si no existe, lo crea con todos sus datos.
     *
     * Atomicidad: todo en una sola transacción.
     * Concurrencia: SERIALIZABLE para evitar actualizaciones simultáneas incorrectas.
     */
    public void actualizarOCrearProducto(String referencia, String nombre, String tipo, BigDecimal precio, int cantidad, String nifArtista)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // ¿Existe el producto?
            String sqlCheck = "SELECT stock FROM Merchandising WHERE referencia = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlCheck)) {
                ps.setString(1, referencia);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next()) {
                        // Existe: incrementar stock
                        String sqlUpd =
                            "UPDATE Merchandising SET stock = stock + ? WHERE referencia = ?";
                        try (PreparedStatement psUpd = con.prepareStatement(sqlUpd)) {
                            psUpd.setInt(1, cantidad);
                            psUpd.setString(2, referencia);
                            psUpd.executeUpdate();
                        }
                    } else {
                        // No existe: verificar artista y crear producto
                        String sqlArt = "SELECT 1 FROM Artista WHERE NIF = ?";
                        try (PreparedStatement psA = con.prepareStatement(sqlArt)) {
                            psA.setString(1, nifArtista);
                            try (ResultSet rsA = psA.executeQuery()) {
                                if (!rsA.next()) {
                                    throw new SQLException("Artista no encontrado: " + nifArtista);
                                }
                            }
                        }

                        String sqlIns =
                            "INSERT INTO Merchandising (referencia, nombre, tipo, precio, stock) " +
                            "VALUES (?, ?, ?, ?, ?)";
                        try (PreparedStatement psIns = con.prepareStatement(sqlIns)) {
                            psIns.setString(1, referencia);
                            psIns.setString(2, nombre);
                            psIns.setString(3, tipo);
                            psIns.setBigDecimal(4, precio);
                            psIns.setInt(5, cantidad);
                            psIns.executeUpdate();
                        }

                        // Asociar artista al producto
                        String sqlTener =
                            "INSERT INTO Tener_merch (NIF_Artista, ref_merch) VALUES (?, ?) " +
                            "ON CONFLICT DO NOTHING";
                        try (PreparedStatement psTener = con.prepareStatement(sqlTener)) {
                            psTener.setString(1, nifArtista);
                            psTener.setString(2, referencia);
                            psTener.executeUpdate();
                        }
                    }
                }
            }

            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // T17 – COMPRA DE MERCHANDISING
    // =========================================================================

    /**
     * Realiza la compra de un producto de merchandising por un cliente.
     * Verifica stock suficiente, descuenta el stock y registra la compra.
     *
     * Atomicidad: verificación + descuento + registro en una sola transacción.
     * Concurrencia: SERIALIZABLE para evitar sobre-ventas simultáneas.
     */
    public void comprarMerchandising(String referencia, int cantidad, String nifCliente)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // Verificar stock con bloqueo
            String sqlStock =
                "SELECT stock FROM Merchandising WHERE referencia = ? FOR UPDATE";
            try (PreparedStatement ps = con.prepareStatement(sqlStock)) {
                ps.setString(1, referencia);
                try (ResultSet rs = ps.executeQuery()) {
                    if (!rs.next()) throw new SQLException("Producto no encontrado.");
                    int stock = rs.getInt("stock");
                    if (stock < cantidad) {
                        throw new SQLException(
                            "Stock insuficiente. Disponible: " + stock +
                            ", solicitado: " + cantidad);
                    }
                }
            }

            // Descontar stock
            String sqlUpd =
                "UPDATE Merchandising SET stock = stock - ? WHERE referencia = ?";
            try (PreparedStatement ps = con.prepareStatement(sqlUpd)) {
                ps.setInt(1, cantidad);
                ps.setString(2, referencia);
                ps.executeUpdate();
            }

            // Registrar compra (una fila por unidad)
            String sqlIns =
                "INSERT INTO Comprar_Merch (NIF_Cliente, ref_merch) VALUES (?, ?) " +
                "ON CONFLICT DO NOTHING";
            try (PreparedStatement ps = con.prepareStatement(sqlIns)) {
                ps.setString(1, nifCliente);
                ps.setString(2, referencia);
                ps.executeUpdate();
            }

            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // CONSULTAS
    // =========================================================================

    /**
     * Devuelve todos los productos de merchandising con su artista asociado.
     * Consulta compleja con JOIN.
     */
    public List<Merchandasing> listarProductos() throws SQLException {
        String sql =
            "SELECT m.referencia, m.nombre, m.tipo, m.precio, m.stock, " +
            "       a.nombre_artistico " +
            "FROM Merchandising m " +
            "LEFT JOIN Tener_merch tm ON tm.ref_merch = m.referencia " +
            "LEFT JOIN Artista a ON a.NIF = tm.NIF_Artista " +
            "ORDER BY a.nombre_artistico, m.nombre";

        List<Merchandasing> lista = new ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql);
                 ResultSet rs = ps.executeQuery()) {
                while (rs.next()) {
                    Merchandasing m = new Merchandasing();
                    m.setReferencia(rs.getString("referencia"));
                    m.setNombre(rs.getString("nombre"));
                    m.setTipo(rs.getString("tipo"));
                    m.setPrecio(rs.getBigDecimal("precio"));
                    m.setStock(rs.getInt("stock"));
                    m.setNombreArtista(rs.getString("nombre_artistico"));
                    lista.add(m);
                }
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
        return lista;
    }
}
