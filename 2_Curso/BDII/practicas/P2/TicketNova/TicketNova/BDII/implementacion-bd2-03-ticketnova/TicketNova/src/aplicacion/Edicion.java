/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package aplicacion;
import java.sql.Date;

/**
 *
 * @author alumnogreibd
 */
public class Edicion {
    
    private int idEvento;     // FK a Evento — parte de la clave primaria
    private Date fecha;       // DATE — parte de la clave primaria
    private int aforo;        // INT not null, debe ser > 0
    
    // Datos que vienen de JOINs (no son columnas de Edicion, pero útiles en la vista)
    private String nombreEvento;  // viene de JOIN con Evento
    private String nombreLocal;   // viene de JOIN con Local a través de Realizar_en
    private int idLocal;          // id del local asignado
    
    private String direccionLocal; 
    private int aforoDisponible; //calculado como aforo - entradasVendidas
    
    public Edicion() {}
    
    public Edicion(int idEvento, Date fecha, int aforo) {
        this.idEvento = idEvento;
        this.fecha = fecha;
        this.aforo = aforo;
    }
    
    // Getters y Setters
    public int getIdEvento() { return idEvento; }
    public void setIdEvento(int idEvento) { this.idEvento = idEvento; }
    
    public Date getFecha() { return fecha; }
    public void setFecha(Date fecha) { this.fecha = fecha; }
    
    public int getAforo() { return aforo; }
    public void setAforo(int aforo) { this.aforo = aforo; }
    
    public String getNombreEvento() { return nombreEvento; }
    public void setNombreEvento(String nombreEvento) { this.nombreEvento = nombreEvento; }
    
    public String getNombreLocal() { return nombreLocal; }
    public void setNombreLocal(String nombreLocal) { this.nombreLocal = nombreLocal; }
    
    public int getIdLocal() { return idLocal; }
    public void setIdLocal(int idLocal) { this.idLocal = idLocal; }
    
    public String getDireccionLocal() { return this.direccionLocal; }
    public void setDireccionLocal(String l) { this.direccionLocal = l; }
    
    public int getAforoDisponible() { return this.aforoDisponible; }
    public void setAforoDisponible(int a) { this.aforoDisponible = a; }
    
    @Override
    public String toString() {
        return (nombreEvento != null ? nombreEvento : "Evento " + idEvento) + " — " + fecha;
    }
    
}