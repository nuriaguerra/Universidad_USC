/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package model;

import java.math.BigDecimal;
import java.sql.Date;

/**
 * Representa el resultado de una compra de entradas.
 */

/**
 *
 * @author alumnogreibd
 */
public class CompraEntrada {
    
     private int idCompra;
    private int idEntrada;
    private int idEvento;
    private Date fechaEdicion;
    private String nifCliente;
    private Date fechaCompra;
 
    public CompraEntrada() {}
 
    public int getIdCompra(){ return this.idCompra; }
    public void setIdCompra(int v) { this.idCompra = v; }
 
    public int getIdEntrada() { return this.idEntrada; }
    public void setIdEntrada(int v){ this.idEntrada = v; }
 
    public int getIdEvento() { return this.idEvento; }
    public void setIdEvento(int v) { this.idEvento = v; }
 
    public Date getFechaEdicion() { return this.fechaEdicion; }
    public void setFechaEdicion(Date v) { this.fechaEdicion = v; }
 
    public String getNifCliente() { return this.nifCliente; }
    public void setNifCliente(String v) { this.nifCliente = v; }
 
    public Date getFechaCompra(){ return this.fechaCompra; }
    public void setFechaCompra(Date v) { this.fechaCompra = v; }
    
}
