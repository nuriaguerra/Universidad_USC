package aplicacion;

import java.util.ArrayList;
import java.util.List;

/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */



/**
 *
 * @author basesdatos
 */
public class Usuario {
    
    private String nif;
    private String nombre;
    private String apellidos;
    private String correo;
    private String password;
    private boolean activo;
    
    private List<String> telefonos;

    // jerarquía solapada
    private boolean cliente;
    private boolean artista;
    private boolean admin;
    
   public Usuario() {
       this.telefonos = new ArrayList<>();
   }

    public Usuario(String nif, String nombre, String apellidos, String correo, String password) {
        this.nif = nif;
        this.nombre = nombre;
        this.apellidos = apellidos;
        this.correo = correo;
        this.password = password;
        this.activo = true;
        this.telefonos = new ArrayList<>();
    }

    public String getNif() { return nif; }
    public void setNif(String nif) { this.nif = nif; }

    public String getNombre() { return nombre; }
    public void setNombre(String nombre) { this.nombre = nombre; }

    public String getApellidos() { return apellidos; }
    public void setApellidos(String apellidos) { this.apellidos = apellidos; }

    public String getCorreo() { return correo; }
    public void setCorreo(String correo) { this.correo = correo; }

    public boolean isActivo() { return activo; }
    public void setActivo(boolean activo) { this.activo = activo; }
    
    public List<String> getTelefonos() { return telefonos; }
    public void setTelefonos(List<String> telefonos) { this.telefonos = telefonos; }

    public void addTelefono(String telefono) {
        this.telefonos.add(telefono);
    }

    // ROLES (jerarquía solapada)

    public boolean isCliente() { return cliente; }
    public void setCliente(boolean cliente) { this.cliente = cliente; }

    public boolean isArtista() { return artista; }
    public void setArtista(boolean artista) { this.artista = artista; }

    public boolean isAdmin() { return admin; }
    public void setAdmin(boolean admin) { this.admin = admin; }

    public String getNombreCompleto() {
        return nombre + " " + apellidos;
    }

}