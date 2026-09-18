/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gui;

import dao.EntradaDAO;
import model.Edicion;
 
import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.sql.SQLException;
import java.util.List;

/**
 * Pantalla principal del cliente: lista de ediciones disponibles.
 * Desde aquí se accede a la compra de entradas.
 * (Simplificada – en el proyecto completo formaría parte del menú general.)
 */

/**
 *
 * @author alumnogreibd
 */
public class PantallaSeleccionEdicion extends JFrame {
    
    private final String     nifCliente;
    private final EntradaDAO dao = new EntradaDAO();
 
    private JTable  tabla;
    private DefaultTableModel modelo;
    private List<Edicion> ediciones;
    private JButton btnIrEvento, btnSalir;
 
    public PantallaSeleccionEdicion(String nifCliente) {
        this.nifCliente = nifCliente;
        initUI();
        cargarEdiciones();
    }
 
    private void initUI() {
        setTitle("Selección de Evento – TicketNova");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(700, 420);
        setLocationRelativeTo(null);
 
        // Tabla
        String[] cols = {"Evento", "Fecha", "Dirección", "Aforo disponible"};
        modelo = new DefaultTableModel(cols, 0) {
            @Override public boolean isCellEditable(int r, int c) { return false; }
        };
        tabla = new JTable(modelo);
        tabla.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);
        tabla.getTableHeader().setReorderingAllowed(false);
 
        JScrollPane scroll = new JScrollPane(tabla);
 
        // Botones
        btnIrEvento = new JButton("Comprar entradas");
        btnIrEvento.setBackground(new Color(30, 90, 180));
        btnIrEvento.setForeground(Color.WHITE);
        btnIrEvento.setEnabled(false);
        btnSalir    = new JButton("Salir");
 
        tabla.getSelectionModel().addListSelectionListener(
            e -> btnIrEvento.setEnabled(tabla.getSelectedRow() >= 0));
 
        btnIrEvento.addActionListener(e -> abrirCompra());
        btnSalir.addActionListener(e -> System.exit(0));
 
        JPanel pnlBotones = new JPanel(new FlowLayout(FlowLayout.RIGHT));
        pnlBotones.add(btnSalir);
        pnlBotones.add(btnIrEvento);
 
        add(scroll, BorderLayout.CENTER);
        add(pnlBotones, BorderLayout.SOUTH);
    }
 
    private void cargarEdiciones() {
        try {
            ediciones = dao.buscarEdicionesDisponibles();
            modelo.setRowCount(0);
            for (Edicion ed : ediciones) {
                modelo.addRow(new Object[]{
                    ed.getNombreEvento(),
                    ed.getFecha(),
                    ed.getDireccionLocal(),
                    ed.getAforoDisponible()
                });
            }
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error al cargar eventos: " + ex.getMessage(),
                "Error", JOptionPane.ERROR_MESSAGE);
        }
    }
 
    private void abrirCompra() {
        int fila = tabla.getSelectedRow();
        if (fila < 0) return;
        Edicion ed = ediciones.get(fila);
        new PantallaCompraEntrada(nifCliente, ed).setVisible(true);
        dispose();
    }
 
    public static void main(String[] args) {
        SwingUtilities.invokeLater(() ->
            new PantallaSeleccionEdicion("12345678A").setVisible(true));
    }
    
}
