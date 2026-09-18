/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package model;

import java.math.BigDecimal; 
import java.sql.Date; 

/*Representa una edición de un evento (id_evento + fecha)*/

/**
 *
 * @author alumnogreibd
 */
public class Edicion {
    private int idEvento; 
    private Date fecha; 
    private int aforo; 
    private String nombreEvento; 
    private String direccionLocal; 
    private int aforoDisponible; //calculado como aforo - entradasVendidas
    
    public Edicion() {}
    
    public Edicion(int idEvento, Date fecha, int aforo){
        this.idEvento = idEvento; 
        this.fecha = fecha; 
        this.aforo = aforo; 
    }
    
    //Getters y setters 
    public int getIdEvento() { return this.idEvento; }
    public void setIdEvento(int v) { this.idEvento = v; }
    public Date getFecha() { return this.fecha; }
    public void setFecha(Date f) { this.fecha = f; }
    public String getNombreEvento() { return this.nombreEvento; }
    public void setNombreEvento(String n) { this.nombreEvento = n; }
    public String getDireccionLocal() { return this.direccionLocal; }
    public void setDireccionLocal(String l) { this.direccionLocal = l; }
    public int getAforo() { return this.aforo; }
    public void setAforo(int a) { this.aforo = a; }
    public int getAforoDisponible() { return this.aforoDisponible; }
    public void setAforoDisponible(int a) { this.aforoDisponible = a; }
    
    @Override
    public String toString( ){
        return this.nombreEvento + " - " + this.fecha; 
    }
    
}
