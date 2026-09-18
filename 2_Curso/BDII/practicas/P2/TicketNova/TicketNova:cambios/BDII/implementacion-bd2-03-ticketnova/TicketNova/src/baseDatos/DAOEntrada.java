/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;
import aplicacion.*;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;

/**
 *
 * @author alumnogreibd
 */
public class DAOEntrada extends AbstractDAO {
    
    // Constructor del DAO
    public DAOEntrada(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    // =========================================================================
    // CONSULTA EDICIONES DISPONIBLES
    // =========================================================================
    public List<Edicion> buscarEdicionesDisponibles() {

        List<Edicion> resultado = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select e.id as id_evento, e.nombre, ed.fecha, ed.aforo, " +
                "ed.aforo - count(ce.idCompra) as disponible " +
                "from Evento e " +
                "join Edicion ed on e.id = ed.id_evento " +
                "left join Comprar_Entrada ce " +
                "on ce.id_evento = ed.id_evento and ce.fecha_edicion = ed.fecha " +
                "group by e.id, e.nombre, ed.fecha, ed.aforo " +
                "having ed.aforo - count(ce.idCompra) > 0 " +
                "order by ed.fecha";

            stm = con.prepareStatement(sql);
            rs = stm.executeQuery();

            while (rs.next()) {

                Edicion ed = new Edicion();
                ed.setIdEvento(rs.getInt("id_evento"));
                ed.setNombreEvento(rs.getString("nombre"));
                ed.setFecha(rs.getDate("fecha"));
                ed.setAforo(rs.getInt("aforo"));
                ed.setAforoDisponible(rs.getInt("disponible"));

                resultado.add(ed);
            }

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return resultado;
    }

    // =========================================================================
    // TIPOS DE ENTRADA
    // =========================================================================
    public List<Entrada> buscarTiposEntrada() {

        List<Entrada> resultado = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql = "select id, precio, tipo from Entrada order by precio";
            stm = con.prepareStatement(sql);
            rs = stm.executeQuery();

            while (rs.next()) {
                Entrada en = new Entrada(
                    rs.getInt("id"),
                    rs.getBigDecimal("precio"),
                    rs.getString("tipo")
                );
                resultado.add(en);
            }

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return resultado;
    }

    // =========================================================================
    // AFORO DISPONIBLE
    // =========================================================================
    public int obtenerAforoDisponible(int idEvento, Date fecha) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select ed.aforo - count(ce.idCompra) as disponible " +
                "from Edicion ed " +
                "left join Comprar_Entrada ce " +
                "on ce.id_evento = ed.id_evento and ce.fecha_edicion = ed.fecha " +
                "where ed.id_evento = ? and ed.fecha = ? " +
                "group by ed.aforo";

            stm = con.prepareStatement(sql);
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);

            rs = stm.executeQuery();

            if (rs.next()) {
                return rs.getInt("disponible");
            }

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return 0;
    }

    // =========================================================================
    // COMPRA DE ENTRADAS (FALTA QUE TE DABA ERROR)
    // =========================================================================
    public List<Integer> comprarEntradas(int idEvento, Date fecha,
                                         String nifCliente, int idEntrada,
                                         int cantidad) throws SQLException {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        List<Integer> ids = new ArrayList<>();

        try {

            con.setAutoCommit(false);
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // comprobar aforo
            String sqlAforo =
                "select ed.aforo - count(ce.idCompra) as disponible " +
                "from Edicion ed " +
                "left join Comprar_Entrada ce " +
                "on ce.id_evento = ed.id_evento and ce.fecha_edicion = ed.fecha " +
                "where ed.id_evento = ? and ed.fecha = ? " +
                "group by ed.aforo for update";

            stm = con.prepareStatement(sqlAforo);
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            rs = stm.executeQuery();

            int disponible = 0;
            if (rs.next()) disponible = rs.getInt("disponible");

            if (disponible < cantidad) {
                con.rollback();
                throw new SQLException("No hay aforo suficiente");
            }

            rs.close();
            stm.close();

            // insertar compras
            String sqlInsert =
                "insert into Comprar_Entrada " +
                "(id_entrada, id_evento, fecha_edicion, nif_cliente, fechaCompra) " +
                "values (?, ?, ?, ?, current_date) returning idCompra";

            stm = con.prepareStatement(sqlInsert);

            for (int i = 0; i < cantidad; i++) {

                stm.setInt(1, idEntrada);
                stm.setInt(2, idEvento);
                stm.setDate(3, fecha);
                stm.setString(4, nifCliente);

                rs = stm.executeQuery();
                if (rs.next()) {
                    ids.add(rs.getInt("idCompra"));
                }
                rs.close();
            }

            con.commit();

        } catch (SQLException e) {
            con.rollback();
            throw e;
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return ids;
    }

    // =========================================================================
    // SALIR DE LISTA DE ESPERA (FALTA)
    // =========================================================================
    public void salirDeListaEspera(int idEvento, Date fecha, String nifCliente) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {

            String sql =
                "delete from Inscribirse " +
                "where nif_cliente = ? " +
                "and id_listaespera = (select id from lista_espera " +
                "where id_evento = ? and fecha_edicion = ?)";

            stm = con.prepareStatement(sql);
            stm.setString(1, nifCliente);
            stm.setInt(2, idEvento);
            stm.setDate(3, fecha);

            stm.executeUpdate();

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    // =========================================================================
    // HISTORIAL (igual que tenías)
    // =========================================================================
    public List<CompraEntrada> historialComprasCliente(String nif) {

        List<CompraEntrada> resultado = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select * from Comprar_Entrada where nif_cliente = ? order by fechaCompra desc";

            stm = con.prepareStatement(sql);
            stm.setString(1, nif);

            rs = stm.executeQuery();

            while (rs.next()) {

                CompraEntrada c = new CompraEntrada();
                c.setIdCompra(rs.getInt("idCompra"));
                c.setIdEntrada(rs.getInt("id_entrada"));
                c.setIdEvento(rs.getInt("id_evento"));
                c.setFechaCompra(rs.getDate("fechaCompra"));

                resultado.add(c);
            }

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return resultado;
    }
}