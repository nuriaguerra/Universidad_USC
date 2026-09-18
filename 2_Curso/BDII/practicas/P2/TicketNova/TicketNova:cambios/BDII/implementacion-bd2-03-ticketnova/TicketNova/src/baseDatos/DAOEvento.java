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
public class DAOEvento extends AbstractDAO {
    
    //Constructor
    public DAOEvento(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    //Crear evento y devuelve su id.
    public int crearEvento(String nombre, String descripcion, List<String> categorias) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql = "insert into Evento (nombre, descripcion) values (?, ?) returning id";

            stm = con.prepareStatement(sql);
            stm.setString(1, nombre);
            stm.setString(2, descripcion);

            rs = stm.executeQuery();

            int idEvento = -1;

            if (rs.next()) {
                idEvento = rs.getInt(1);
            }

            // Asignación de categorías
            if (categorias != null) {
                for (String cat : categorias) {
                    asignarCategoria(con, idEvento, cat);
                }
            }

            return idEvento;

        } catch (SQLException e) {
            System.out.println("Error al crear evento: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return -1;
    }

    //Editar evento, modifica nombre y descripción de un evento.
    public void editarEvento(int idEvento, String nombre, String descripcion) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {

            String sql = "update Evento set nombre = ?, descripcion = ? where id = ?";

            stm = con.prepareStatement(sql);
            stm.setString(1, nombre);
            stm.setString(2, descripcion);
            stm.setInt(3, idEvento);

            stm.executeUpdate();

        } catch (SQLException e) {
            System.out.println("Error al editar evento: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Borrar evento, elimina un evento si no tiene ediciones asociadas.
    public void borrarEvento(int idEvento) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            // Comprobar ediciones
            String check = "select count(*) from Edicion where id_evento = ?";
            stm = con.prepareStatement(check);
            stm.setInt(1, idEvento);
            rs = stm.executeQuery();

            if (rs.next() && rs.getInt(1) > 0) {
                throw new SQLException("El evento tiene ediciones y no se puede borrar.");
            }

            stm.close();

            // Borrar evento
            String sql = "delete from Evento where id = ?";
            stm = con.prepareStatement(sql);
            stm.setInt(1, idEvento);
            stm.executeUpdate();

        } catch (SQLException e) {
            System.out.println("Error al borrar evento: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { 
                if (stm != null){ 
                    stm.close();
                } 
            } catch (SQLException e) {}
            try { 
                if (rs != null){ 
                    rs.close();
                } 
            } catch (SQLException e) {}
        }
    }

    //Crea una edición de un evento.
    public void crearEdicion(int idEvento, Date fecha, int aforo, int idLocal, String nifAdmin) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {

            // Insert edición
            String sql = "insert into Edicion (id_evento, fecha, aforo) values (?, ?, ?)";
            stm = con.prepareStatement(sql);
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            stm.setInt(3, aforo);
            stm.executeUpdate();
            stm.close();

            // Local
            String sqlLocal =
                "insert into Realizar_en (id_local, id_evento, fecha_edicion) values (?, ?, ?)";

            stm = con.prepareStatement(sqlLocal);
            stm.setInt(1, idLocal);
            stm.setInt(2, idEvento);
            stm.setDate(3, fecha);
            stm.executeUpdate();
            stm.close();

            // Admin
            String sqlAdm =
                "insert into Administrar (id_evento, fecha, NIF_Admin) values (?, ?, ?)";

            stm = con.prepareStatement(sqlAdm);
            stm.setInt(1, idEvento);
            stm.setDate(2, fecha);
            stm.setString(3, nifAdmin);
            stm.executeUpdate();

        } catch (SQLException e) {
            System.out.println("Error al crear edición: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { 
                if (stm != null) {
                    stm.close();
                } 
            } catch (SQLException e) {}
        }
    }

    //Consultar evento

    public Evento obtenerEventoPorId(int idEvento) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql = "select id, nombre, descripcion from Evento where id = ?";

            stm = con.prepareStatement(sql);
            stm.setInt(1, idEvento);

            rs = stm.executeQuery();

            if (rs.next()) {
                return new Evento(
                    rs.getInt("id"),
                    rs.getString("nombre"),
                    rs.getString("descripcion")
                );
            }

        } catch (SQLException e) {
            System.out.println("Error al obtener evento: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return null;
    }

    //Categoria de un evento

    public List<String> obtenerCategoriasDeEvento(int idEvento) {

        List<String> lista = new ArrayList<>();

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql = "select nombre_categoria from Pertenecer where id_evento = ?";

            stm = con.prepareStatement(sql);
            stm.setInt(1, idEvento);

            rs = stm.executeQuery();

            while (rs.next()) {
                lista.add(rs.getString("nombre_categoria"));
            }

        } catch (SQLException e) {
            System.out.println("Error al obtener categorías: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return lista;
    }

    //Asignar categoria

    private void asignarCategoria(Connection con, int idEvento, String categoria)
            throws SQLException {

        String sql = "insert into Pertenecer (id_evento, nombre_categoria) values (?, ?)";

        try (PreparedStatement ps = con.prepareStatement(sql)) {
            ps.setInt(1, idEvento);
            ps.setString(2, categoria);
            ps.executeUpdate();
        }
    }
    
    // Obtener todas las categorías disponibles en el sistema
    public List<String> obtenerCategorias() {
        List<String> lista = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;
        try {
            stm = con.prepareStatement("SELECT nombre FROM Categoria ORDER BY nombre");
            rs = stm.executeQuery();
            while (rs.next()) lista.add(rs.getString("nombre"));
        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
        }
        return lista;
    }
    
    // Reemplaza todas las categorías de un evento
    public void actualizarCategorias(int idEvento, java.util.List<String> categorias) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        try {
            // Borrar las existentes
            stm = con.prepareStatement("DELETE FROM Pertenecer WHERE id_evento = ?");
            stm.setInt(1, idEvento);
            stm.executeUpdate();
            stm.close();

            // Insertar las nuevas
            for (String cat : categorias) {
                asignarCategoria(con, idEvento, cat);
            }
        } catch (SQLException e) {
            System.out.println("Error actualizando categorías: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }
}