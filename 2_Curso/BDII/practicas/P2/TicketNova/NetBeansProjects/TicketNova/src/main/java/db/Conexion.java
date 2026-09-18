/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package db;

import java.sql.Connection; 
import java.sql. DriverManager; 
import java.sql.SQLException; 

/*Gestiona la conexión a la base de datos PostgreSL de TicketNova*/

/**
 *
 * @author alumnogreibd
 */
public class Conexion {
    
    private static final String URL = "jdbc:postgresql://localhost:5432/ticketnova"; 
    private static final String USUARIO = "postgres"; 
    private static final String PASSWORD = "postgres"; 
    
    private Conexion(){}
    
    /*Devuelve una conexión con autocommit desactivado
    para poder gestionar transacciones manualmente (atomicidad)*/
    public static Connection getConexion() throws SQLException{
        try {
            Class.forName("org.postgresql.Driver"); 
        } catch (ClassNotFoundException e) {
            throw new SQLException("Driver PosgreSQL no encontrado.", e);
        }
    
        Connection con = DriverManager.getConnection(URL, USUARIO, PASSWORD); 
        con.setAutoCommit(false); 
        return con; 
    }
    
    /*Hace commit y cierra la conexión*/
    public static void confirmar(Connection con)  {
        if(con != null) {
            try { con.commit(); } catch (SQLException ignored){}
            try { con.close(); } catch (SQLException ignored) {}
        }
    }
    
    /*Hace rollback y cierra la conexión*/
    public static void cancelar(Connection con) {
        if(con != null) {
            try { con.rollback(); } catch (SQLException ignored){}
            try { con.close(); } catch (SQLException ignored) {}
        }
    }
}
