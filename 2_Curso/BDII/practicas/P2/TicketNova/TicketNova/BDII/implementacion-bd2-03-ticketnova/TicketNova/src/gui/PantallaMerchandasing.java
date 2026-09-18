package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.math.BigDecimal;
import java.sql.SQLException;
import java.util.List;

/**
 * Pantalla de compra y gestión de merchandising (T17 y T12).
 * Clientes: ven la tabla y pueden comprar.
 * Artistas/Admin: además pueden crear nuevos productos.
 */
public class PantallaMerchandasing extends JFrame {

    private final DAOMerchandising dao;
    private final String nifUsuario;

    private DefaultTableModel modelo;
    private List<Merchandasing> productos;
    private JTable tabla;

    public PantallaMerchandasing(String nifUsuario, DAOMerchandising dao) {
        this.nifUsuario = nifUsuario;
        this.dao = dao;
        initUI();
        cargarProductos();
    }

    private void initUI() {
        setTitle("Merchandising – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(680, 420);
        setLocationRelativeTo(null);

        JPanel panel = new JPanel(new BorderLayout(0, 8));
        panel.setBorder(BorderFactory.createEmptyBorder(10, 12, 10, 12));
        panel.setBackground(Color.WHITE);

        JLabel lblTitulo = new JLabel("Seleccione un artículo:");
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 14));
        panel.add(lblTitulo, BorderLayout.NORTH);

        // Tabla
        String[] cols = {"Nombre", "Artista", "Referencia", "Precio (€)", "Stock"};
        modelo = new DefaultTableModel(cols, 0) {
            @Override public boolean isCellEditable(int r, int c) { return false; }
        };
        tabla = new JTable(modelo);
        tabla.setRowHeight(22);
        tabla.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);
        panel.add(new JScrollPane(tabla), BorderLayout.CENTER);

        // Panel inferior
        JPanel pnlInf = new JPanel(new FlowLayout(FlowLayout.LEFT, 10, 5));
        pnlInf.setBackground(Color.WHITE);
        pnlInf.add(new JLabel("Cantidad:"));
        JSpinner spnCantidad = new JSpinner(new SpinnerNumberModel(1, 1, 99, 1));
        pnlInf.add(spnCantidad);

        JButton btnComprar = new JButton("Comprar");
        btnComprar.setBackground(new Color(30, 90, 180));
        btnComprar.setForeground(Color.WHITE);
        btnComprar.setFocusPainted(false);
        btnComprar.setEnabled(false);

        JButton btnNuevo = new JButton("Nuevo producto");

        pnlInf.add(btnComprar);
        pnlInf.add(Box.createHorizontalStrut(40));
        pnlInf.add(btnNuevo);
        panel.add(pnlInf, BorderLayout.SOUTH);

        tabla.getSelectionModel().addListSelectionListener(
            e -> btnComprar.setEnabled(tabla.getSelectedRow() >= 0));

        btnComprar.addActionListener(e -> {
            int fila = tabla.getSelectedRow();
            if (fila < 0) return;
            Merchandasing m = productos.get(fila);
            int cant = (Integer) spnCantidad.getValue();
            comprar(m, cant);
        });

        btnNuevo.addActionListener(e ->
            new PantallaNuevoMerchandising(nifUsuario, this).setVisible(true));

        add(panel);
    }

    public void cargarProductos() {
        try {
            productos = dao.listarProductos();
            modelo.setRowCount(0);
            for (Merchandasing m : productos) {
                modelo.addRow(new Object[]{
                    m.getNombre(), m.getNombreArtista(),
                    m.getReferencia(), m.getPrecio(), m.getStock()
                });
            }
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error al cargar productos: " + ex.getMessage(),
                "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void comprar(Merchandasing m, int cantidad) {
        BigDecimal total = m.getPrecio().multiply(BigDecimal.valueOf(cantidad));
        int confirm = JOptionPane.showConfirmDialog(this,
            "Comprar " + cantidad + " x " + m.getNombre() +
            "\nTotal: " + total + " €\n¿Confirmar?",
            "Confirmar compra", JOptionPane.YES_NO_OPTION);
        if (confirm != JOptionPane.YES_OPTION) return;

        try {
            dao.comprarMerchandising(m.getReferencia(), cantidad, nifUsuario);
            JOptionPane.showMessageDialog(this,
                "Compra realizada. Total: " + total + " €");
            cargarProductos(); // refrescar stock
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error: " + ex.getMessage(), "Error", JOptionPane.ERROR_MESSAGE);
        }
    }
}
