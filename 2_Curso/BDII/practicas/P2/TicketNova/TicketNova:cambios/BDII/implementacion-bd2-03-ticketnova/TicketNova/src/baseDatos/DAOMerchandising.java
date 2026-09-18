/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;
import aplicacion.*;
import java.sql.*;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;

/**
 *
 * @author alumnogreibd
 */
public class DAOMerchandising extends AbstractDAO{
    
    public DAOMerchandising(Connection conexion, aplicacion.FachadaAplicacion fa) {
        super.setConexion(conexion);
        super.setFachadaAplicacion(fa);
    }

    // Actualizar o crear producto

    /**
     * Si el producto existe, incrementa el stock.
     * Si no existe, lo crea y lo asocia a un artista.
     */
    public void actualizarOCrearProducto(
            String referencia,
            String nombre,
            String tipo,
            BigDecimal precio,
            int cantidad,
            String nifArtista) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            // comprobar existencia del producto
            String sqlCheck = "select stock from Merchandising where referencia = ?";

            stm = con.prepareStatement(sqlCheck);
            stm.setString(1, referencia);
            rs = stm.executeQuery();

            if (rs.next()) {

                // actualizar stock
                stm.close();

                String sqlUpd =
                    "update Merchandising set stock = stock + ? where referencia = ?";

                stm = con.prepareStatement(sqlUpd);
                stm.setInt(1, cantidad);
                stm.setString(2, referencia);
                stm.executeUpdate();

            } else {

                stm.close();

                // verificar artista
                String sqlArt = "select 1 from Artista where NIF = ?";
                stm = con.prepareStatement(sqlArt);
                stm.setString(1, nifArtista);
                rs = stm.executeQuery();

                if (!rs.next()) {
                    throw new SQLException("artista no encontrado: " + nifArtista);
                }

                stm.close();

                // insertar producto
                String sqlIns =
                    "insert into Merchandising (referencia, nombre, tipo, precio, stock) " +
                    "values (?, ?, ?, ?, ?)";

                stm = con.prepareStatement(sqlIns);
                stm.setString(1, referencia);
                stm.setString(2, nombre);
                stm.setString(3, tipo);
                stm.setBigDecimal(4, precio);
                stm.setInt(5, cantidad);
                stm.executeUpdate();

                stm.close();

                // asociar artista
                String sqlRel =
                    "insert into Tener_Merch (NIF_Artista, ref_merch) values (?, ?)";

                stm = con.prepareStatement(sqlRel);
                stm.setString(1, nifArtista);
                stm.setString(2, referencia);
                stm.executeUpdate();
            }

        } catch (SQLException e) {
            System.out.println("error al actualizar o crear producto: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }
    }

    /**
     * Realiza la compra de merchandising descontando stock.
     */
    public void comprarMerchandising(String referencia, int cantidad, String nifCliente) {

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            // comprobar stock
            String sqlStock =
                "select stock from Merchandising where referencia = ?";

            stm = con.prepareStatement(sqlStock);
            stm.setString(1, referencia);
            rs = stm.executeQuery();

            if (!rs.next()) {
                throw new SQLException("producto no encontrado");
            }

            int stock = rs.getInt("stock");

            if (stock < cantidad) {
                throw new SQLException("stock insuficiente. disponible: " + stock);
            }

            stm.close();

            // actualizar stock
            String sqlUpd =
                "update Merchandising set stock = stock - ? where referencia = ?";

            stm = con.prepareStatement(sqlUpd);
            stm.setInt(1, cantidad);
            stm.setString(2, referencia);
            stm.executeUpdate();

            stm.close();

            // registrar compra
            String sqlIns =
                "insert into Comprar_Merch (NIF_Cliente, ref_merch) values (?, ?)";

            stm = con.prepareStatement(sqlIns);
            stm.setString(1, nifCliente);
            stm.setString(2, referencia);
            stm.executeUpdate();

        } catch (SQLException e) {
            System.out.println("error en compra de merchandising: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }
    }


    /**
     * Devuelve todos los productos de merchandising.
     */
    public List<Merchandising> listarProductos() {

        List<Merchandising> resultado = new ArrayList<>();

        Connection con = this.getConexion();
        PreparedStatement stm = null;
        ResultSet rs = null;

        try {

            String sql =
                "select m.referencia, m.nombre, m.tipo, m.precio, m.stock, " +
                "a.nombre_artistico " +
                "from Merchandising m " +
                "left join Tener_Merch tm on tm.ref_merch = m.referencia " +
                "left join Artista a on a.NIF = tm.NIF_Artista " +
                "order by a.nombre_artistico, m.nombre";

            stm = con.prepareStatement(sql);
            rs = stm.executeQuery();

            while (rs.next()) {

                Merchandising m = new Merchandising();

                m.setReferencia(rs.getString("referencia"));
                m.setNombre(rs.getString("nombre"));
                m.setTipo(rs.getString("tipo"));
                m.setPrecio(rs.getBigDecimal("precio"));
                m.setStock(rs.getInt("stock"));
                m.setNombreArtista(rs.getString("nombre_artistico"));

                resultado.add(m);
            }

        } catch (SQLException e) {
            System.out.println("error al listar productos: " + e.getMessage());
            this.getFachadaAplicacion().muestraExcepcion(e.getMessage());
        } finally {
            try { if (stm != null) stm.close(); } catch (SQLException e) {}
            try { if (rs != null) rs.close(); } catch (SQLException e) {}
        }

        return resultado;
    }
}