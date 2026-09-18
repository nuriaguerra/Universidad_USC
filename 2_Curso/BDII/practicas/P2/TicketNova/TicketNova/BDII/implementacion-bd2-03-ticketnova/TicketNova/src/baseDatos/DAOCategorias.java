/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package baseDatos;
import aplicacion.Categoria;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;
/**
 *
 * @author basesdatos
 */
public class DAOCategorias extends AbstractDAO {
   
    //Consultar todas las categorías registradas en la base de datos.
    
    //Constructor del DAO.
    //Recibe la conexión a la base de datos y la fachada de la aplicación
    public DAOCategorias (Connection conexion, aplicacion.FachadaAplicacion fa){
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    //Devuelve todas las categorías existentes en la base de datos.
    public java.util.List<Categoria> consultarCategorias(){
        // Lista donde se almacenarán los resultados
        List<Categoria> resultado = new ArrayList<>();
        
        Categoria categoriaActual; // Objeto que representa cada categoría recuperada
        
        //recursos JDBC
        Connection con;
        PreparedStatement stmCategorias=null;
        ResultSet rsCategorias = null;

        con=this.getConexion();

        try  {
            
        
        //Se obtienen todas las categorías ordenadas por nombre (opcional
        // pero recomendable para mostrar en interfaz de usuario).
        
        String sql = "select nombre, descripcion from Categoria order by nombre";
        stmCategorias = con.prepareStatement(sql);
        
        //ejecutamos la consulta
        rsCategorias=stmCategorias.executeQuery();
        
        // Recorremos cada fila del ResultSet y construimos objetos Categoria
        while (rsCategorias.next())
        {
            categoriaActual = new Categoria(rsCategorias.getString("nombre"), rsCategorias.getString("descripcion"));
            resultado.add(categoriaActual);
        }

        } catch (SQLException e){  
          System.out.println("Error SQL al consultar categorías: " + e.getMessage());
          this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            
            //cerramos recursos JDBC
            try {
                if (stmCategorias != null) stmCategorias.close();
            } catch (SQLException e) {
                System.out.println("Imposible cerrar PreparedStatement");
            }

            try {
                if (rsCategorias != null) rsCategorias.close();
            } catch (SQLException e) {
                System.out.println("Imposible cerrar ResultSet");
            }
        }
        return resultado;
    }
}
