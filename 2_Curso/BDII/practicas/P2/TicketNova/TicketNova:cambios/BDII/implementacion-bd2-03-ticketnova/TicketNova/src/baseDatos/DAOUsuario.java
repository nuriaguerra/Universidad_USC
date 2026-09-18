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
public class DAOUsuario extends AbstractDAO{
    
    public DAOUsuario(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    /**
     * Registra un usuario en la base de datos.
     */
    public void registrarUsuario(
            String nif,
            String nombre,
            String apellidos,
            String correo,
            String password,
            String telefono) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {

            String sql =
                "insert into Usuario (NIF, nombre, apellidos, correo, contrasena, activo) " +
                "values (?, ?, ?, ?, crypt(?, gen_salt('bf')), true)";

            stm = con.prepareStatement(sql);
            stm.setString(1, nif);
            stm.setString(2, nombre);
            stm.setString(3, apellidos);
            stm.setString(4, correo);
            stm.setString(5, password);

            stm.executeUpdate();

            stm.close();

            if (telefono != null && !telefono.isBlank()) {

                String sqlTel =
                    "insert into Telefono (NIF_Usuario, telefono) values (?, ?)";

                stm = con.prepareStatement(sqlTel);
                stm.setString(1, nif);
                stm.setString(2, telefono);
                stm.executeUpdate();
            }

        } catch (SQLException e) {
            System.out.println("error al registrar usuario: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }
    
    // Asignar rol cliente (inserta en tabla Cliente)
    public void asignarRolCliente(String nif) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        try {
            stm = con.prepareStatement(
                "INSERT INTO Cliente (NIF, puntos_fidelidad) VALUES (?, 0)"
            );
            stm.setString(1, nif);
            stm.executeUpdate();
        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    // Asignar rol administrador (inserta en tabla Administrador)
    public void asignarRolAdministrador(String nif) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        try {
            // Generamos un código de admin único con timestamp
            String codAdmin = "ADM-" + nif.substring(0, Math.min(4, nif.length()))
                              + "-" + (System.currentTimeMillis() % 10000);
            stm = con.prepareStatement(
                "INSERT INTO Administrador (NIF, cod_admin) VALUES (?, ?)"
            );
            stm.setString(1, nif);
            stm.setString(2, codAdmin);
            stm.executeUpdate();
        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    // Asignar rol artista (inserta en Artista y sus géneros)
    public void asignarRolArtista(String nif, String nombreArtistico, String generos) throws SQLException {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        try {
            stm = con.prepareStatement(
                "INSERT INTO Artista (NIF, nombre_artistico) VALUES (?, ?)"
            );
            stm.setString(1, nif);
            stm.setString(2, nombreArtistico);
            stm.executeUpdate();
            stm.close();

            // Insertar géneros (separados por coma)
            if (generos != null && !generos.isBlank()) {
                for (String gen : generos.split(",")) {
                    String g = gen.trim();
                    if (!g.isEmpty()) {
                        stm = con.prepareStatement(
                            "INSERT INTO Genero_Artista (NIF_Artista, genero) VALUES (?, ?)"
                        );
                        stm.setString(1, nif);
                        stm.setString(2, g);
                        stm.executeUpdate();
                        stm.close();
                    }
                }
            }
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    public java.util.List<String> obtenerRoles(String nif) {
        java.util.List<String> roles = new java.util.ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;
        try {
            // ¿Es cliente?
            stm = con.prepareStatement("SELECT 1 FROM Cliente WHERE NIF = ?");
            stm.setString(1, nif);
            rs = stm.executeQuery();
            if (rs.next()) roles.add("cliente");
            stm.close();

            // ¿Es administrador?
            stm = con.prepareStatement("SELECT 1 FROM Administrador WHERE NIF = ?");
            stm.setString(1, nif);
            rs = stm.executeQuery();
            if (rs.next()) roles.add("administrador");
            stm.close();

            // ¿Es artista?
            stm = con.prepareStatement("SELECT 1 FROM Artista WHERE NIF = ?");
            stm.setString(1, nif);
            rs = stm.executeQuery();
            if (rs.next()) roles.add("artista");

        } catch (SQLException e) {
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
        }
        return roles;
    }

    /**
     * Comprueba credenciales de usuario.
     */
    public Usuario autenticar(String correo, String password) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select NIF, nombre, apellidos, correo " +
                "from Usuario " +
                "where correo = ? " +
                "and contrasena = crypt(?, contrasena) " +
                "and activo = true";

            stm = con.prepareStatement(sql);
            stm.setString(1, correo);
            stm.setString(2, password);

            rs = stm.executeQuery();

            if (rs.next()) {

                Usuario u = new Usuario();

                u.setNif(rs.getString("nif"));
                u.setNombre(rs.getString("nombre"));
                u.setApellidos(rs.getString("apellidos"));
                u.setCorreo(rs.getString("correo"));

                return u;
            }

        } catch (SQLException e) {
            System.out.println("error en autenticación: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return null;
    }

    //Comprobaciones
    public boolean existeNIF(String nif) {
        return existeCampo("nif", nif);
    }

    public boolean existeCorreo(String correo) {
        return existeCampo("correo", correo);
    }

    public boolean existeNombreArtistico(String nombre) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select 1 from Artista where nombre_artistico = ?";

            stm = con.prepareStatement(sql);
            stm.setString(1, nombre);

            rs = stm.executeQuery();

            return rs.next();

        } catch (SQLException e) {
            System.out.println("error comprobando artista: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return false;
    }

    //Comprobacion si existe ese campo
    private boolean existeCampo(String campo, String valor) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select 1 from Usuario where " + campo + " = ?";

            stm = con.prepareStatement(sql);
            stm.setString(1, valor);

            rs = stm.executeQuery();

            return rs.next();

        } catch (SQLException e) {
            System.out.println("error comprobando campo: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return false;
    }
}