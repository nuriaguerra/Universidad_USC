/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package model;
import java.sql.Date; 

/*Representa una Lista de espera asociada a una edición de un evento*/
/**
 *
 * @author alumnogreibd
 */
public class ListaEspera {
    private int id; 
    private Date fechaCreacion; 
    private int idEvento; 
    private Date fechaEdicion; 
    
    public ListaEspera(){}
    
    public ListaEspera(int id, Date fechaCreacion, int idEvento, Date fechaEdicion) {
        this.id = id; 
        this.fechaCreacion = fechaCreacion; 
        this.idEvento = idEvento; 
        this.fechaEdicion = fechaEdicion; 
    }
    
    public int  getId() { return this.id; }
    public void setId(int v) { this.id = v; }
 
    public Date getFechaCreacion() { return this.fechaCreacion; }
    public void setFechaCreacion(Date v) { this.fechaCreacion = v; }
 
    public int  getIdEvento() { return this.idEvento; }
    public void setIdEvento(int v) { this.idEvento = v; }
 
    public Date getFechaEdicion() { return this.fechaEdicion; }
    public void setFechaEdicion(Date v) { this.fechaEdicion = v; }
    
    
}
