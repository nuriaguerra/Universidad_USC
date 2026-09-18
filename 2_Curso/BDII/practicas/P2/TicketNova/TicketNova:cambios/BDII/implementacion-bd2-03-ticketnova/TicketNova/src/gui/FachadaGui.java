/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package gui;
import baseDatos.FachadaBaseDatos;

/**
 *
 * @author alumno
 */
public class FachadaGui {
    private aplicacion.FachadaAplicacion fa;
    private FachadaBaseDatos fbd;
    
    public FachadaGui(aplicacion.FachadaAplicacion fa, FachadaBaseDatos fbd) {
        this.fa  = fa;
        this.fbd = fbd;
    } 
    
    public void iniciaVista() {
        //arrancamos con PantallaInicio
        new PantallaInicio(fbd).setVisible(true);
    }
    
   
    public void muestraExcepcion(String txt) {
        javax.swing.JOptionPane.showMessageDialog(null, txt, "Error", javax.swing.JOptionPane.ERROR_MESSAGE);
    }
}
