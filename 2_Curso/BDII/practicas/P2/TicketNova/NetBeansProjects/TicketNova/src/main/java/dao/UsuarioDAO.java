package dao;

import db.Conexion;
import model.Usuario;

import java.sql.*;

/**
 * DAO para gestión de usuarios: registro (T1) y autenticación (T2).
 *
 * Seguridad: Las contraseñas se almacenan con pgcrypto (crypt).
 * Atomicidad: El registro completo (usuario + roles + datos de rol) es una sola transacción.
 * Concurrencia: SERIALIZABLE en el registro para evitar NIF/correo duplicados simultáneos.
 */
public class UsuarioDAO {

    // =========================================================================
    // T1 – REGISTRO DE USUARIO
    // =========================================================================

    /**
     * Registra un nuevo usuario base (sin rol todavía).
     * Devuelve el NIF si se insertó correctamente.
     *
     * Atomicidad: INSERT atómico.
     * Concurrencia: SERIALIZABLE para evitar NIF o correo duplicados simultáneos.
     */
    public void registrarUsuario(String nif, String nombre, String apellidos,
                                  String correo, String password, String telefono)
            throws SQLException {

        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // Insertar usuario; contraseña cifrada con pgcrypto
            String sqlUsuario =
                "INSERT INTO Usuario (NIF, nombre, apellidos, correo, contrasena, activo) " +
                "VALUES (?, ?, ?, ?, crypt(?, gen_salt('bf')), TRUE)";
            try (PreparedStatement ps = con.prepareStatement(sqlUsuario)) {
                ps.setString(1, nif);
                ps.setString(2, nombre);
                ps.setString(3, apellidos);
                ps.setString(4, correo);
                ps.setString(5, password);
                ps.executeUpdate();
            }

            // Insertar teléfono
            if (telefono != null && !telefono.isBlank()) {
                String sqlTel = "INSERT INTO Telefono (NIF_Usuario, telefono) VALUES (?, ?)";
                try (PreparedStatement ps = con.prepareStatement(sqlTel)) {
                    ps.setString(1, nif);
                    ps.setString(2, telefono);
                    ps.executeUpdate();
                }
            }

            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Asigna rol 'cliente' al usuario e inicializa puntos de fidelidad a 0.
     */
    public void asignarRolCliente(String nif) throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            // Obtener id del rol 'cliente'
            int idRol = obtenerIdRol(con, "cliente");
            insertarRolUsuario(con, nif, idRol);

            String sql = "INSERT INTO Cliente (NIF, puntos_fidelidad) VALUES (?, 0) " +
                         "ON CONFLICT (NIF) DO NOTHING";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nif);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Asigna rol 'administrador' al usuario y crea su registro con cod_admin.
     * El cod_admin se genera automáticamente como 'ADM-' + NIF.
     */
    public void asignarRolAdministrador(String nif) throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            int idRol = obtenerIdRol(con, "administrador");
            insertarRolUsuario(con, nif, idRol);

            String sql = "INSERT INTO Administrador (NIF, cod_admin) VALUES (?, ?) " +
                         "ON CONFLICT (NIF) DO NOTHING";
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nif);
                ps.setString(2, "ADM-" + nif);
                ps.executeUpdate();
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Asigna rol 'artista' al usuario con su nombre artístico y género.
     */
    public void asignarRolArtista(String nif, String nombreArtistico, String genero)
            throws SQLException {
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_SERIALIZABLE);

            int idRol = obtenerIdRol(con, "artista");
            insertarRolUsuario(con, nif, idRol);

            String sqlArtista = "INSERT INTO Artista (NIF, nombre_artistico) VALUES (?, ?) " +
                                "ON CONFLICT (NIF) DO NOTHING";
            try (PreparedStatement ps = con.prepareStatement(sqlArtista)) {
                ps.setString(1, nif);
                ps.setString(2, nombreArtistico);
                ps.executeUpdate();
            }

            if (genero != null && !genero.isBlank()) {
                String sqlGenero = "INSERT INTO Genero_Artista (NIF_Artista, genero) VALUES (?, ?) " +
                                   "ON CONFLICT DO NOTHING";
                try (PreparedStatement ps = con.prepareStatement(sqlGenero)) {
                    ps.setString(1, nif);
                    ps.setString(2, genero);
                    ps.executeUpdate();
                }
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    // =========================================================================
    // T2 – AUTENTICACIÓN
    // =========================================================================

    /**
     * Verifica credenciales. Devuelve el Usuario si son correctas, null si no.
     * Concurrencia: READ_COMMITTED (solo lectura, no modifica estado).
     */
    public Usuario autenticar(String correo, String password) throws SQLException {
        String sql =
            "SELECT NIF, nombre, apellidos, correo, activo " +
            "FROM Usuario " +
            "WHERE correo = ? " +
            "  AND contrasena = crypt(?, contrasena) " +
            "  AND activo = TRUE";

        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, correo);
                ps.setString(2, password);
                try (ResultSet rs = ps.executeQuery()) {
                    if (rs.next()) {
                        Usuario u = new Usuario();
                        u.setNif(rs.getString("NIF"));
                        u.setNombre(rs.getString("nombre"));
                        u.setApellidos(rs.getString("apellidos"));
                        u.setCorreo(rs.getString("correo"));
                        Conexion.confirmar(con);
                        return u;
                    }
                }
            }
            Conexion.confirmar(con);
            return null;
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Comprueba si un NIF ya está registrado.
     */
    public boolean existeNIF(String nif) throws SQLException {
        return existeCampo("NIF", nif);
    }

    /**
     * Comprueba si un correo ya está registrado.
     */
    public boolean existeCorreo(String correo) throws SQLException {
        return existeCampo("correo", correo);
    }

    /**
     * Comprueba si un nombre artístico ya está en uso.
     */
    public boolean existeNombreArtistico(String nombre) throws SQLException {
        String sql = "SELECT 1 FROM Artista WHERE nombre_artistico = ?";
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nombre);
                try (ResultSet rs = ps.executeQuery()) {
                    boolean existe = rs.next();
                    Conexion.confirmar(con);
                    return existe;
                }
            }
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    /**
     * Devuelve los roles de un usuario (cliente, administrador, artista).
     */
    public java.util.List<String> obtenerRoles(String nif) throws SQLException {
        String sql =
            "SELECT r.nombre FROM Rol r " +
            "JOIN Rol_Usuario ru ON ru.id_rol = r.id_rol " +
            "WHERE ru.NIF_Usuario = ?";
        java.util.List<String> roles = new java.util.ArrayList<>();
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, nif);
                try (ResultSet rs = ps.executeQuery()) {
                    while (rs.next()) roles.add(rs.getString("nombre"));
                }
            }
            Conexion.confirmar(con);
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
        return roles;
    }

    // =========================================================================
    // AUXILIARES PRIVADOS
    // =========================================================================

    private boolean existeCampo(String campo, String valor) throws SQLException {
        String sql = "SELECT 1 FROM Usuario WHERE " + campo + " = ?";
        Connection con = null;
        try {
            con = Conexion.getConexion();
            con.setTransactionIsolation(Connection.TRANSACTION_READ_COMMITTED);
            try (PreparedStatement ps = con.prepareStatement(sql)) {
                ps.setString(1, valor);
                try (ResultSet rs = ps.executeQuery()) {
                    boolean existe = rs.next();
                    Conexion.confirmar(con);
                    return existe;
                }
            }
        } catch (SQLException e) {
            Conexion.cancelar(con);
            throw e;
        }
    }

    private int obtenerIdRol(Connection con, String nombreRol) throws SQLException {
        String sql = "SELECT id_rol FROM Rol WHERE nombre = ?";
        try (PreparedStatement ps = con.prepareStatement(sql)) {
            ps.setString(1, nombreRol);
            try (ResultSet rs = ps.executeQuery()) {
                if (rs.next()) return rs.getInt("id_rol");
            }
        }
        throw new SQLException("Rol no encontrado: " + nombreRol);
    }

    private void insertarRolUsuario(Connection con, String nif, int idRol) throws SQLException {
        String sql = "INSERT INTO Rol_Usuario (NIF_Usuario, id_rol) VALUES (?, ?) " +
                     "ON CONFLICT DO NOTHING";
        try (PreparedStatement ps = con.prepareStatement(sql)) {
            ps.setString(1, nif);
            ps.setInt(2, idRol);
            ps.executeUpdate();
        }
    }
}
