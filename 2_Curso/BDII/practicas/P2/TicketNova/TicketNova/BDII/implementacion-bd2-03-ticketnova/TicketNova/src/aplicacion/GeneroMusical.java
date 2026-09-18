/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package aplicacion;

/**
 *
 * @author alumnogreibd
 */
public class GeneroMusical {

    private String nifArtista;
    private String nombreArtistico;
    private String genero;

    public GeneroMusical() {}

    public GeneroMusical(String nifArtista, String nombreArtistico, String genero) {
        this.nifArtista = nifArtista;
        this.nombreArtistico = nombreArtistico;
        this.genero = genero;
    }

    public String getNifArtista() {
        return nifArtista;
    }

    public void setNifArtista(String nifArtista) {
        this.nifArtista = nifArtista;
    }

    public String getNombreArtistico() {
        return nombreArtistico;
    }

    public void setNombreArtistico(String nombreArtistico) {
        this.nombreArtistico = nombreArtistico;
    }

    public String getGenero() {
        return genero;
    }

    public void setGenero(String genero) {
        this.genero = genero;
    }

    @Override
    public String toString() {
        return genero;
    }
}