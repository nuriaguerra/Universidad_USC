package model;

public class Usuario {
    private String nif;
    private String nombre;
    private String apellidos;
    private String correo;
    private boolean activo;

    public Usuario() {}

    public String getNif()           { return nif; }
    public void   setNif(String v)   { this.nif = v; }
    public String getNombre()        { return nombre; }
    public void   setNombre(String v){ this.nombre = v; }
    public String getApellidos()     { return apellidos; }
    public void   setApellidos(String v) { this.apellidos = v; }
    public String getCorreo()        { return correo; }
    public void   setCorreo(String v){ this.correo = v; }
    public boolean isActivo()        { return activo; }
    public void   setActivo(boolean v){ this.activo = v; }

    public String getNombreCompleto() { return nombre + " " + apellidos; }
}
