/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package aplicacion;



/**
 *
 * @author basesdatos
 */
public class FachadaAplicacion {
    
    private gui.FachadaGui fgui;
    private baseDatos.FachadaBaseDatos fbd;
    
    public FachadaAplicacion() {
        fbd  = new baseDatos.FachadaBaseDatos(this);
        fgui = new gui.FachadaGui(this, fbd);
    }
    
    public static void main(String[] args) {
        FachadaAplicacion fa = new FachadaAplicacion();
        fa.iniciaInterfazUsuario();
    }
 
    public void iniciaInterfazUsuario(){
        fgui.iniciaVista();
    }
    
    public void muestraExcepcion(String e) {
        fgui.muestraExcepcion(e);
    }

    // Getters de DAOs para que las ventanas puedan usarlos
    public baseDatos.DAOUsuario getDaoUsuario() { 
        return fbd.getDaoUsuario(); 
    }
    public baseDatos.DAOEvento getDaoEvento(){ 
        return fbd.getDaoEvento(); 
    }
    public baseDatos.DAOEdicion getDaoEdicion() { 
        return fbd.getDaoEdicion(); 
    }
    public baseDatos.DAOLocal getDaoLocal() { 
        return fbd.getDaoLocal(); 
    }
    public baseDatos.DAOEntrada getDaoEntrada() { 
        return fbd.getDaoEntrada(); 
    }
    public baseDatos.DAOMerchandising getDaoMerchandising(){ 
        return fbd.getDaoMerchandising(); 
    }
}
