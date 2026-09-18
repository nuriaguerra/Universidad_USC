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
public class DAOLocal extends AbstractDAO{
    
    //Constructor
    public DAOLocal(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }
    
    //Insertar un nuevo local (transaccion T3)
    // Devuelve el local con el id generado por la BD, o null si falla.
    
    public Local insertar(Local local) {
        // Primero verificamos que no exista otro con mismo nombre Y dirección
        if (buscarPorNombreYDireccion(local.getNombre(), local.getDireccion()) != null) {
            this.getFachadaAplicacion().muestraExcepcion(
                "Ya existe un local con ese nombre y dirección.");
            return null;
        }

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // RETURNING id: PostgreSQL nos devuelve el id SERIAL generado
            stm = con.prepareStatement(
                "INSERT INTO Local (nombre, direccion, telefono, capacidad) " +
                "VALUES (?, ?, ?, ?) RETURNING id"
            );
            stm.setString(1, local.getNombre());
            stm.setString(2, local.getDireccion());
            // El teléfono puede ser null — setString lo maneja bien
            stm.setString(3, local.getTelefono());
            stm.setInt(4, local.getCapacidad());

            rs = stm.executeQuery();
            if (rs.next()) {
                local.setId(rs.getInt("id")); // guardamos el id que asignó la BD
            }
            return local;

        } catch (SQLException e) {
            System.out.println("Error al insertar local: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
            return null;
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Buscar un local por su ID
    public Local buscarPorId(int id) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            stm = con.prepareStatement(
                "SELECT id, nombre, direccion, telefono, capacidad " +
                "FROM Local WHERE id = ?"
            );
            stm.setInt(1, id);
            rs = stm.executeQuery();

            if (rs.next()) {
                return new Local(
                    rs.getInt("id"),
                    rs.getString("nombre"),
                    rs.getString("direccion"),
                    rs.getString("telefono"),   // puede devolver null, está bien
                    rs.getInt("capacidad")
                );
            }

        } catch (SQLException e) {
            System.out.println("Error al buscar local: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return null;
    }

    //Buscar todos los locales
    public List<Local> buscarTodos() {
        List<Local> lista = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            stm = con.prepareStatement(
                "SELECT id, nombre, direccion, telefono, capacidad " +
                "FROM Local ORDER BY nombre"
            );
            rs = stm.executeQuery();

            while (rs.next()) {
                lista.add(new Local(
                    rs.getInt("id"),
                    rs.getString("nombre"),
                    rs.getString("direccion"),
                    rs.getString("telefono"),
                    rs.getInt("capacidad")
                ));
            }

        } catch (SQLException e) {
            System.out.println("Error al listar locales: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return lista;
    }

    //Buscar local por nombre Y dirección (control de unicidad)
    public Local buscarPorNombreYDireccion(String nombre, String direccion) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // Comparación insensible a mayúsculas con LOWER()
            stm = con.prepareStatement(
                "SELECT id, nombre, direccion, telefono, capacidad FROM Local " +
                "WHERE LOWER(nombre) = LOWER(?) AND LOWER(direccion) = LOWER(?)"
            );
            stm.setString(1, nombre);
            stm.setString(2, direccion);
            rs = stm.executeQuery();

            if (rs.next()) {
                return new Local(
                    rs.getInt("id"),
                    rs.getString("nombre"),
                    rs.getString("direccion"),
                    rs.getString("telefono"),
                    rs.getInt("capacidad")
                );
            }

        } catch (SQLException e) {
            System.out.println("Error comprobando unicidad: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return null;
    }

    //Búsqueda con filtros opcionales
    //Construye la query dinámicamente según qué filtros vienen rellenos.
    // Si los campos están vacíos o null no se añade ese filtro.
    
    public List<Local> buscarConFiltros(String nombre, String direccion) {
        List<Local> lista = new ArrayList<>();
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            
            List<String> condiciones = new ArrayList<>();
            StringBuilder sql = new StringBuilder(
                    "SELECT id, nombre, direccion, telefono, capacidad FROM Local"
            );

            if (nombre != null && !nombre.isBlank())
                condiciones.add(" LOWER(nombre) LIKE LOWER(?)");
            if (direccion != null && !direccion.isBlank())
                condiciones.add(" LOWER(direccion) LIKE LOWER(?)");
            
            if (!condiciones.isEmpty()) {
                sql.append(" WHERE ");
                sql.append(String.join(" AND ", condiciones));
    }

            sql.append(" ORDER BY nombre");

            stm = con.prepareStatement(sql.toString());

            int idx = 1;
            // El % actúa como comodín: busca cualquier texto que contenga el filtro
            if (nombre != null && !nombre.isBlank())
                stm.setString(idx++, "%" + nombre + "%");
            if (direccion != null && !direccion.isBlank())
                stm.setString(idx++, "%" + direccion + "%");

            rs = stm.executeQuery();
            while (rs.next()) {
                lista.add(new Local(
                    rs.getInt("id"),
                    rs.getString("nombre"),
                    rs.getString("direccion"),
                    rs.getString("telefono"),
                    rs.getInt("capacidad")
                ));
            }

        } catch (SQLException e) {
            System.out.println("Error en búsqueda con filtros: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
        return lista;
    }

    //Actualizar datos de un local existente
    public void actualizar(Local local) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;

        try {
            stm = con.prepareStatement(
                "UPDATE Local SET nombre = ?, direccion = ?, " +
                "telefono = ?, capacidad = ? WHERE id = ?"
            );
            stm.setString(1, local.getNombre());
            stm.setString(2, local.getDireccion());
            stm.setString(3, local.getTelefono());   // puede ser null
            stm.setInt(4, local.getCapacidad());
            stm.setInt(5, local.getId());

            int filas = stm.executeUpdate();
            if (filas == 0) {
                this.getFachadaAplicacion().muestraExcepcion(
                    "No se encontró el local con ID " + local.getId());
            }

        } catch (SQLException e) {
            System.out.println("Error al actualizar local: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }

    //Eliminar local (solo si no tiene ediciones asignadas)
    public boolean eliminar(int idLocal) {
        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {
            // Paso 1: comprobar si el local tiene ediciones asignadas
            stm = con.prepareStatement(
                "SELECT COUNT(*) FROM Realizar_en WHERE id_local = ?"
            );
            stm.setInt(1, idLocal);
            rs = stm.executeQuery();
            rs.next();
            int cuenta = rs.getInt(1);
            stm.close();

            if (cuenta > 0) {
                this.getFachadaAplicacion().muestraExcepcion(
                    "No se puede eliminar: el local tiene " + cuenta +
                    " edición(es) asignada(s).");
                return false;
            }

            // Paso 2: si no tiene ediciones, borrar
            stm = con.prepareStatement("DELETE FROM Local WHERE id = ?");
            stm.setInt(1, idLocal);
            stm.executeUpdate();
            return true;

        } catch (SQLException e) {
            System.out.println("Error al eliminar local: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
            return false;
        } finally {
            try { if (rs  != null) rs.close();  } catch (SQLException e) {}
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
        }
    }
    
}
