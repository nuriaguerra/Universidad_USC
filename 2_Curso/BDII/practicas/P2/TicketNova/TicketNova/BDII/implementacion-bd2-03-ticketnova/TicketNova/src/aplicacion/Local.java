/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package aplicacion;

/**
 *
 * @author alumnogreibd
 */
public class Local {
    
    private int id;           // id - lo genera la BD, no tú
    private String nombre;    // varchar(150) not null
    private String direccion; // varchar(200) not null
    private String telefono;  // varchar(15) - puede ser null
    private int capacidad;    // int not null, debe ser > 0
    
    // Constructor vacío - necesario para cuando lees de la BD
    public Local() {}
    
    // Constructor con todos los campos (para crear uno nuevo sin id)
    public Local(String nombre, String direccion, String telefono, int capacidad) {
        this.nombre = nombre;
        this.direccion = direccion;
        this.telefono = telefono;
        this.capacidad = capacidad;
    }
    
    // Constructor completo (cuando ya tienes el id de la BD)
    public Local(int id, String nombre, String direccion, String telefono, int capacidad) {
        this.id = id;
        this.nombre = nombre;
        this.direccion = direccion;
        this.telefono = telefono;
        this.capacidad = capacidad;
    }
    
    // Getters y Setters — NetBeans puede generarlos automáticamente:
    
    public int getId() { return id; }
    public void setId(int id) { this.id = id; }
    
    public String getNombre() { return nombre; }
    public void setNombre(String nombre) { this.nombre = nombre; }
    
    public String getDireccion() { return direccion; }
    public void setDireccion(String direccion) { this.direccion = direccion; }
    
    public String getTelefono() { return telefono; }
    public void setTelefono(String telefono) { this.telefono = telefono; }
    
    public int getCapacidad() { return capacidad; }
    public void setCapacidad(int capacidad) { this.capacidad = capacidad; }
    
    // Útil para mostrar el local en un JComboBox o JList
    @Override
    public String toString() {
        return nombre + " — " + direccion + " (cap. " + capacidad + ")";
    }
}
