/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package baseDatos;

import aplicacion.FachadaAplicacion;
import java.io.*;
import java.sql.*;
import java.util.Properties;

/**
 *
 * @author basesdatos
 */
public class FachadaBaseDatos {
    
    private FachadaAplicacion fa;
    private Connection conexion;
    
    // Todos los DAOs — uno por entidad principal
    private DAOUsuario     daoUsuario;
    private DAOEvento      daoEvento;
    private DAOEdicion     daoEdicion;
    private DAOLocal       daoLocal;
    private DAOEntrada     daoEntrada;
    private DAOMerchandising daoMerchandising;

    public FachadaBaseDatos (FachadaAplicacion fa){
        
        this.fa=fa;
        Properties config = new Properties();

        try {
            FileInputStream f = new FileInputStream("baseDatos.properties");
            config.load(f);
            f.close();
            
            Properties usuario = new Properties();
            usuario.setProperty("user", config.getProperty("usuario"));
            usuario.setProperty("password", config.getProperty("clave"));
            
            this.conexion = DriverManager.getConnection(
                "jdbc:" + config.getProperty("gestor") + "://" +
                config.getProperty("servidor") + ":" +
                config.getProperty("puerto") + "/" +
                config.getProperty("baseDatos"),
                usuario
            );

            // Crear todos los DAOs con la misma conexión compartida
            daoUsuario       = new DAOUsuario(conexion, fa);
            daoEvento        = new DAOEvento(conexion, fa);
            daoEdicion       = new DAOEdicion(conexion, fa);
            daoLocal         = new DAOLocal(conexion, fa);
            daoEntrada       = new DAOEntrada(conexion, fa);
            daoMerchandising = new DAOMerchandising(conexion, fa);


        } catch (FileNotFoundException e) {
            fa.muestraExcepcion("No se encontró baseDatos.properties: " + e.getMessage());
        } catch (IOException e) {
            fa.muestraExcepcion("Error leyendo configuración: " + e.getMessage());
        } catch (SQLException e) {
            fa.muestraExcepcion("Error conectando a la base de datos: " + e.getMessage());
        }
    }
    
    // Getters para que FachadaAplicacion pueda acceder a los DAOs
    public DAOUsuario      getDaoUsuario()       { return daoUsuario; }
    public DAOEvento       getDaoEvento()        { return daoEvento; }
    public DAOEdicion      getDaoEdicion()       { return daoEdicion; }
    public DAOLocal        getDaoLocal()         { return daoLocal; }
    public DAOEntrada      getDaoEntrada()       { return daoEntrada; }
    public DAOMerchandising getDaoMerchandising(){ return daoMerchandising; }

    public void muestraExcepcion(String msg) {
        fa.muestraExcepcion(msg);
    }
}
