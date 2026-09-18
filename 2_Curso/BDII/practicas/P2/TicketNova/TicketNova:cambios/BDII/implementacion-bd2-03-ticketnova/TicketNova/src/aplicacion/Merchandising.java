/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package aplicacion;

import java.math.BigDecimal;

/**
 *
 * @author alumnogreibd
 */
public class Merchandising {
    
    private String referencia;
    private String nombre;
    private String tipo;
    private BigDecimal precio;
    private int stock;
    private String nombreArtista; // campo calculado por JOIN

    public Merchandising() {}

    public String getReferencia() { return referencia; }
    public void setReferencia(String v)  { this.referencia = v; }
    public String getNombre() { return nombre; }
    public void setNombre(String v)  { this.nombre = v; }
    public String getTipo()  { return tipo; }
    public void setTipo(String v) { this.tipo = v; }
    public BigDecimal getPrecio() { return precio; }
    public void setPrecio(BigDecimal v)  { this.precio = v; }
    public int getStock()  { return stock; }
    public void setStock(int v) { this.stock = v; }
    public String getNombreArtista()  { return nombreArtista; }
    public void setNombreArtista(String v){ this.nombreArtista = v; }

    @Override
    public String toString() { return nombre + " (" + tipo + ") - " + precio + "€"; }
    
}
