/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import java.awt.*;
import java.math.BigDecimal;
import java.sql.SQLException;

/**
 * Pantalla para crear un nuevo producto de merchandising
 */

/**
 *
 * @author alumnogreibd
 */
public class PantallaNuevoMerchandasing extends JFrame {
    
    
    private final MerchandasingDAO dao = new MerchandasingDAO();
    private final String nifArtista;
    private final PantallaMerchandasing origen;

    private JTextField txtNombre, txtTipo, txtPrecio, txtStock, txtReferencia;

    public PantallaNuevoMerchandasing(String nifArtista, PantallaMerchandasing origen) {
        this.nifArtista = nifArtista;
        this.origen     = origen;
        initUI();
    }

    private void initUI() {
        setTitle("Nuevo producto – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(380, 320);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(15, 20, 15, 20));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 5, 5, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;

        txtNombre    = new JTextField(16);
        txtTipo      = new JTextField(16);
        txtPrecio    = new JTextField(10);
        txtStock     = new JTextField(6);
        txtReferencia = new JTextField(12);
        txtReferencia.setEditable(false);
        txtReferencia.setBackground(new Color(230, 230, 230));
        txtReferencia.setToolTipText("La referencia se genera automáticamente");

        int f = 0;
        f = addRow(panel, g, f, "Nombre:", txtNombre);
        f = addRow(panel, g, f, "Tipo:", txtTipo);
        f = addRow(panel, g, f, "Precio (€):", txtPrecio);
        f = addRow(panel, g, f, "Stock inicial:", txtStock);
        f = addRow(panel, g, f, "Artista:", new JLabel(nifArtista));
        f = addRow(panel, g, f, "Referencia:", txtReferencia);

        JLabel lblError = new JLabel(" ");
        lblError.setForeground(Color.RED);
        lblError.setFont(new Font("SansSerif", Font.ITALIC, 11));
        g.gridx = 0; g.gridy = f; g.gridwidth = 2;
        panel.add(lblError, g); f++;

        JButton btnCancelar = new JButton("Cancelar");
        JButton btnCrear    = new JButton("Crear");
        btnCrear.setBackground(new Color(30, 90, 180));
        btnCrear.setForeground(Color.WHITE);
        btnCrear.setFocusPainted(false);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnCancelar);
        pnlBtns.add(btnCrear);
        g.gridy = f; g.gridwidth = 2;
        panel.add(pnlBtns, g);

        btnCancelar.addActionListener(e -> dispose());
        btnCrear.addActionListener(e -> crear(lblError));

        add(panel);
    }

    private void crear(JLabel lblError) {
        String nombre = txtNombre.getText().trim();
        String tipo   = txtTipo.getText().trim();
        String precioStr = txtPrecio.getText().trim();
        String stockStr  = txtStock.getText().trim();

        if (nombre.isBlank() || tipo.isBlank() || precioStr.isBlank() || stockStr.isBlank()) {
            lblError.setText("Rellene todos los campos.");
            return;
        }

        BigDecimal precio;
        int stock;
        try {
            precio = new BigDecimal(precioStr);
            stock  = Integer.parseInt(stockStr);
        } catch (NumberFormatException ex) {
            lblError.setText("Precio o stock no válidos.");
            return;
        }

        // Generar referencia: MERCH-<primeras4LetrasNombre>-<timestamp>
        String referencia = "MERCH-" + nombre.toUpperCase().replaceAll("[^A-Z0-9]", "")
                            .substring(0, Math.min(4, nombre.length())) +
                            "-" + (System.currentTimeMillis() % 100000);

        try {
            dao.actualizarOCrearProducto(referencia, nombre, tipo, precio, stock, nifArtista);
            txtReferencia.setText(referencia);
            JOptionPane.showMessageDialog(this,
                "Producto creado con referencia: " + referencia);
            if (origen != null) origen.cargarProductos();
            dispose();
        } catch (SQLException ex) {
            lblError.setText("Error: " + ex.getMessage());
        }
    }

    private int addRow(JPanel p, GridBagConstraints g, int fila,
                        String etiq, JComponent campo) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        p.add(new JLabel(etiq), g);
        g.gridx = 1;
        p.add(campo, g);
        return fila + 1;
    }
    
    
}
