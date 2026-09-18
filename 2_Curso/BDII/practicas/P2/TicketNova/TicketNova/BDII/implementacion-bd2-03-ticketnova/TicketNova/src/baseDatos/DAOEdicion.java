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
}