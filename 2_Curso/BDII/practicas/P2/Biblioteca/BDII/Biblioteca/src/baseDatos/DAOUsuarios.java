/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package baseDatos;
import aplicacion.Usuario;
import aplicacion.TipoUsuario;
import java.sql.*;
import java.util.ArrayList;
/**
 *
 * @author basesdatos
 */
public class DAOUsuarios extends AbstractDAO {

   public DAOUsuarios (Connection conexion, aplicacion.FachadaAplicacion fa){
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    public Usuario validarUsuario(String idUsuario, String clave){
        Usuario resultado=null;
        Connection con;
        PreparedStatement stmUsuario=null;
        ResultSet rsUsuario;

        con=this.getConexion();

        try {
        stmUsuario=con.prepareStatement("select id_usuario, clave, nombre, direccion, email, tipo_usuario "+
                                        "from usuario "+
                                        "where id_usuario = ? and clave = ?");
        stmUsuario.setString(1, idUsuario);
        stmUsuario.setString(2, clave);
        rsUsuario=stmUsuario.executeQuery();
        if (rsUsuario.next())
        {
            resultado = new Usuario(rsUsuario.getString("id_usuario"), rsUsuario.getString("clave"),
                                      rsUsuario.getString("nombre"), rsUsuario.getString("direccion"),
                                      rsUsuario.getString("email"), TipoUsuario.valueOf(rsUsuario.getString("tipo_usuario")));

        }
        } catch (SQLException e){
          System.out.println(e.getMessage());
          this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        }finally{
          try {stmUsuario.close();} catch (SQLException e){System.out.println("Imposible cerrar cursores");}
        }
        return resultado;
    }

    ArrayList<Usuario> obtenerUsuarios(String id, String nombre) {
        
        ArrayList <Usuario> resultado = new ArrayList<>();
        PreparedStatement stmUsuarios = null;
        Connection con;
        ResultSet rsUsuarios;
        
        con = this.getConexion();
   
        String consulta = "Select id_usuario, clave, nombre, direccion, email, tipo_usuario" +
                " from usuario "; //si no añaden parametros
        
        //Filtamos en funcion de los datos que inserten, id o nombre, ambos o ninguno
        if (!id.isEmpty()) {
            consulta = consulta + "where id_usuario = ? "; //se usan prepareStatements
            
            if (!nombre.isEmpty()){
                consulta = consulta + "and nombre = ? ";
            }
        } else {
            if (!nombre.isEmpty()){
                consulta = consulta + "where nombre = ? ";
            }
        }
        try {
            stmUsuarios = con.prepareStatement(consulta); //llamamos a prepareStatement la consulta que será capturada 
            if (!id.isEmpty()){
                stmUsuarios.setString(1, id);
                if (!nombre.isEmpty()){
                    stmUsuarios.setString (2, nombre); //dos interrogantes que se necesitará substituir
                }
            }else {
                if (!nombre.isEmpty()){
                    stmUsuarios.setString (1, nombre); //solo una interrogante
                }
            }
            
            rsUsuarios = stmUsuarios.executeQuery(); //llamamos al Statement y lo ejecutamos con executeQuery
            
            while (rsUsuarios.next()){
                Usuario usuario = new Usuario (rsUsuarios.getString("id_usuario"), rsUsuarios.getString("clave"), 
                        rsUsuarios.getString("nombre"), rsUsuarios.getString("direccion"), rsUsuarios.getString("email"), 
                        TipoUsuario.valueOf(rsUsuarios.getString("tipo_usuario")));
                
                resultado.add(usuario);
            }
            
        } catch (SQLException e) {
            System.out.println(e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
            
        } finally{
            try {
                stmUsuarios.close();
            } catch (SQLException e){
                System.out.println("Imposible cerrar cursores");            
            }
        }
        return resultado;
    }
}
