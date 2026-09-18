package gui;

import dao.EntradaDAO;
import model.Edicion;
import model.Entrada;

import javax.swing.*;
import java.awt.*;
import java.math.BigDecimal;
import java.sql.Date;
import java.sql.SQLException;
import java.util.List;

/**
 * Pantalla de compra de entradas (Transacción T14).
 * El usuario elige tipo y cantidad; luego pasa a la lista de espera.
 */
public class PantallaCompraEntrada extends JFrame {

    private final String     nifCliente;
    private final Edicion    edicion;
    private final EntradaDAO dao = new EntradaDAO();

    private JComboBox<Entrada> cmbTipo;
    private JSpinner           spnCantidad;
    private JLabel             lblPrecioUnit, lblDisponible, lblTotal;

    public PantallaCompraEntrada(String nifCliente, Edicion edicion) {
        this.nifCliente = nifCliente;
        this.edicion    = edicion;
        initUI();
        cargarDatos();
    }

    private void initUI() {
        setTitle("Comprar entradas – " + edicion.getNombreEvento());
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(440, 320);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(18, 22, 18, 22));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(6, 6, 6, 6);
        g.fill   = GridBagConstraints.HORIZONTAL;
        g.anchor = GridBagConstraints.WEST;

        // Título
        JLabel lblTit = new JLabel("Evento seleccionado: " + edicion.getNombreEvento());
        lblTit.setFont(new Font("SansSerif", Font.BOLD, 13));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 4;
        panel.add(lblTit, g);

        // Número de entradas y tipo
        g.gridy = 1; g.gridwidth = 1;
        panel.add(new JLabel("Número de entradas:"), g);
        spnCantidad = new JSpinner(new SpinnerNumberModel(1, 1, 20, 1));
        g.gridx = 1;
        panel.add(spnCantidad, g);

        g.gridx = 2;
        panel.add(new JLabel("Tipo:"), g);
        cmbTipo = new JComboBox<>();
        g.gridx = 3;
        panel.add(cmbTipo, g);

        // Info de precio y disponibilidad
        g.gridx = 0; g.gridy = 2; g.gridwidth = 2;
        panel.add(new JLabel("Precio (€):"), g);
        lblPrecioUnit = new JLabel("—");
        g.gridx = 2;
        panel.add(lblPrecioUnit, g);

        g.gridx = 0; g.gridy = 3; g.gridwidth = 2;
        panel.add(new JLabel("Plazas disponibles:"), g);
        lblDisponible = new JLabel("—");
        g.gridx = 2;
        panel.add(lblDisponible, g);

        g.gridx = 0; g.gridy = 4; g.gridwidth = 2;
        JLabel lblTotalLbl = new JLabel("Total:");
        lblTotalLbl.setFont(new Font("SansSerif", Font.BOLD, 13));
        panel.add(lblTotalLbl, g);
        lblTotal = new JLabel("—");
        lblTotal.setFont(new Font("SansSerif", Font.BOLD, 13));
        lblTotal.setForeground(new Color(30, 90, 180));
        g.gridx = 2;
        panel.add(lblTotal, g);

        // Botón continuar
        JButton btnContinuar = new JButton("Continuar");
        btnContinuar.setBackground(new Color(30, 90, 180));
        btnContinuar.setForeground(Color.WHITE);
        btnContinuar.setFocusPainted(false);
        g.gridx = 2; g.gridy = 5; g.gridwidth = 2;
        panel.add(btnContinuar, g);

        add(panel);

        // Actualizar total al cambiar tipo o cantidad
        cmbTipo.addActionListener(e -> actualizarTotal());
        spnCantidad.addChangeListener(e -> actualizarTotal());

        btnContinuar.addActionListener(e -> continuar());
    }

    private void cargarDatos() {
        try {
            List<Entrada> tipos = dao.buscarTiposEntrada();
            for (Entrada en : tipos) cmbTipo.addItem(en);

            int disponible = dao.obtenerAforoDisponible(
                edicion.getIdEvento(),
                new Date(edicion.getFecha().getTime())
            );
            lblDisponible.setText(String.valueOf(disponible));
            actualizarTotal();
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error al cargar datos: " + ex.getMessage(),
                "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void actualizarTotal() {
        Entrada seleccionada = (Entrada) cmbTipo.getSelectedItem();
        if (seleccionada == null) return;
        int cantidad = (Integer) spnCantidad.getValue();
        BigDecimal precio = seleccionada.getPrecio();
        lblPrecioUnit.setText(precio + " €");
        lblTotal.setText(precio.multiply(BigDecimal.valueOf(cantidad)) + " €");
    }

    private void continuar() {
        Entrada tipo = (Entrada) cmbTipo.getSelectedItem();
        if (tipo == null) return;
        int cantidad = (Integer) spnCantidad.getValue();

        try {
            int disponible = Integer.parseInt(lblDisponible.getText());
            if (cantidad > disponible) {
                JOptionPane.showMessageDialog(this,
                    "No hay suficientes plazas disponibles (" + disponible + ").",
                    "Sin plazas", JOptionPane.WARNING_MESSAGE);
                return;
            }
        } catch (NumberFormatException ignored) {}

        // Pasar a la lista de espera
        new PantallaListaEspera(nifCliente, edicion, tipo, cantidad).setVisible(true);
        dispose();
    }
}
