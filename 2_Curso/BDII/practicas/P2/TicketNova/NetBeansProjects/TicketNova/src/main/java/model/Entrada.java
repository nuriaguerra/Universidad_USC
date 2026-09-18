/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package model;
import java.math.BigDecimal; 

/*Representa un tipo de entrada (Pista, Grada, VIP) con su precio*/

/**
 *
 * @author alumnogreibd
 */
public class Entrada {
    private int id; 
    private BigDecimal precio; 
    private String tipo; 
    
    public Entrada() {}
    
    public Entrada(int id, BigDecimal precio, String tipo){
        this.id = id; 
        this.precio = precio; 
        this.tipo = tipo; 
    }
    
    public int getId() { return this.id; }
    public void setId(int i) { this.id = i; }
    
    public BigDecimal getPrecio() { return this.precio; }
    public void setPrecio(BigDecimal p) { this.precio = p; }
    
    public String getTipo() { return this.tipo; }
    public void setTipo(String t) { this.tipo = t; }
    
    
    @Override
    public String toString() {
        return tipo + " (" + this.precio + "€)"; 
    } 
}
