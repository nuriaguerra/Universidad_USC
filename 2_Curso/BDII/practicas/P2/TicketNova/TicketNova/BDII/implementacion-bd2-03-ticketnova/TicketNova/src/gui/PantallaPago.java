package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import java.awt.*;
import java.math.BigDecimal;
import java.sql.Date;
import java.sql.SQLException;
import java.util.List;

/**
 * Pantalla de pago de entradas.
 * Permite elegir entre Bizum o tarjeta de crédito y completar la compra (T14).
 */
public class PantallaPago extends JFrame {

    private final DAOEntrada dao;
    private final String         nifCliente;
    private final Edicion        edicion;
    private final Entrada        tipoEntrada;
    private final int            cantidad;
    private final PantallaListaEspera origen; // para notificarle al cerrar

    private JComboBox<String> cmbMetodo;
    private JPanel            pnlBizum, pnlTarjeta;

    public PantallaPago(String nifCliente, Edicion edicion,
                         Entrada tipoEntrada, int cantidad,
                         PantallaListaEspera origen, DAOEntrada dao) {
        this.nifCliente  = nifCliente;
        this.edicion     = edicion;
        this.tipoEntrada = tipoEntrada;
        this.cantidad    = cantidad;
        this.origen      = origen;
        this.dao = dao;
        initUI();
    }

    private void initUI() {
        setTitle("Pago de entradas – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(460, 480);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new BorderLayout(0, 10));
        panel.setBorder(BorderFactory.createEmptyBorder(15, 20, 15, 20));
        panel.setBackground(Color.WHITE);

        // Resumen de compra
        BigDecimal total = tipoEntrada.getPrecio().multiply(BigDecimal.valueOf(cantidad));
        JPanel pnlResumen = new JPanel(new GridLayout(0, 2, 6, 4));
        pnlResumen.setBackground(new Color(245, 247, 252));
        pnlResumen.setBorder(BorderFactory.createTitledBorder("Resumen de compra"));
        pnlResumen.add(new JLabel("Evento seleccionado:"));
        pnlResumen.add(new JLabel(edicion.getNombreEvento()));
        pnlResumen.add(new JLabel("Fecha:"));
        pnlResumen.add(new JLabel(edicion.getFecha().toString()));
        pnlResumen.add(new JLabel("Tipo de entrada:"));
        pnlResumen.add(new JLabel(tipoEntrada.getTipo()));
        pnlResumen.add(new JLabel("Cantidad:"));
        pnlResumen.add(new JLabel(String.valueOf(cantidad)));
        JLabel lblTotal = new JLabel("Total a pagar:");
        lblTotal.setFont(new Font("SansSerif", Font.BOLD, 12));
        JLabel lblTotalVal = new JLabel(total + " €");
        lblTotalVal.setFont(new Font("SansSerif", Font.BOLD, 12));
        lblTotalVal.setForeground(new Color(30, 90, 180));
        pnlResumen.add(lblTotal);
        pnlResumen.add(lblTotalVal);
        panel.add(pnlResumen, BorderLayout.NORTH);

        // Selector de método de pago
        JPanel pnlMetodo = new JPanel(new FlowLayout(FlowLayout.LEFT));
        pnlMetodo.setBackground(Color.WHITE);
        pnlMetodo.add(new JLabel("Método de pago:"));
        cmbMetodo = new JComboBox<>(new String[]{"Tarjeta de crédito", "Bizum"});
        pnlMetodo.add(cmbMetodo);
        panel.add(pnlMetodo, BorderLayout.CENTER);

        // Paneles de datos según método (en CardLayout)
        JPanel pnlDatos = new JPanel(new CardLayout());
        pnlDatos.setBackground(Color.WHITE);

        pnlTarjeta = buildPanelTarjeta();
        pnlBizum   = buildPanelBizum();
        pnlDatos.add(pnlTarjeta, "Tarjeta de crédito");
        pnlDatos.add(pnlBizum,   "Bizum");

        cmbMetodo.addActionListener(e -> {
            CardLayout cl = (CardLayout) pnlDatos.getLayout();
            cl.show(pnlDatos, (String) cmbMetodo.getSelectedItem());
        });

        panel.add(pnlDatos, BorderLayout.SOUTH);

        add(panel);
    }

    private JPanel buildPanelTarjeta() {
        JPanel p = new JPanel(new GridBagLayout());
        p.setBackground(Color.WHITE);
        p.setBorder(BorderFactory.createTitledBorder("Datos de tarjeta"));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(3, 5, 3, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;

        JTextField txtNumero   = new JTextField(16);
        JTextField txtCvc      = new JTextField(4);
        JTextField txtCaducidad = new JTextField(7);
        JTextField txtNombre   = new JTextField(18);
        JTextField txtApellidos = new JTextField(18);
        JTextField txtDireccion = new JTextField(22);
        JTextField txtCP       = new JTextField(6);
        JTextField txtCiudad   = new JTextField(14);
        JTextField txtTelefono = new JTextField(12);

        int f = 0;
        f = addRow(p, g, f, "Nº tarjeta:", txtNumero);
        f = addRow(p, g, f, "CVC:", txtCvc);
        f = addRow(p, g, f, "Fecha exp.:", txtCaducidad);
        f = addRow(p, g, f, "Nombre:", txtNombre);
        f = addRow(p, g, f, "Apellidos:", txtApellidos);
        f = addRow(p, g, f, "Dirección fact.:", txtDireccion);
        f = addRow(p, g, f, "CP:", txtCP);
        f = addRow(p, g, f, "Ciudad:", txtCiudad);
        f = addRow(p, g, f, "Teléfono:", txtTelefono);

        JButton btnCancelar = new JButton("Cancelar");
        JButton btnContinuar = new JButton("Continuar");
        estilizarBoton(btnContinuar);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 6, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnCancelar);
        pnlBtns.add(btnContinuar);
        g.gridx = 0; g.gridy = f; g.gridwidth = 2;
        p.add(pnlBtns, g);

        btnCancelar.addActionListener(e -> cancelar());
        btnContinuar.addActionListener(e -> realizarCompra());
        return p;
    }

    private JPanel buildPanelBizum() {
        JPanel p = new JPanel(new GridBagLayout());
        p.setBackground(Color.WHITE);
        p.setBorder(BorderFactory.createTitledBorder("Datos de Bizum"));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 5, 5, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;

        JTextField txtNombre    = new JTextField(16);
        JTextField txtApellidos = new JTextField(16);
        JTextField txtTelefono  = new JTextField(12);

        int f = 0;
        f = addRow(p, g, f, "Nombre:", txtNombre);
        f = addRow(p, g, f, "Apellidos:", txtApellidos);
        f = addRow(p, g, f, "Teléfono de pago:", txtTelefono);

        JButton btnCancelar = new JButton("Cancelar");
        JButton btnContinuar = new JButton("Continuar");
        estilizarBoton(btnContinuar);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 6, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnCancelar);
        pnlBtns.add(btnContinuar);
        g.gridx = 0; g.gridy = f; g.gridwidth = 2;
        p.add(pnlBtns, g);

        btnCancelar.addActionListener(e -> cancelar());
        btnContinuar.addActionListener(e -> realizarCompra());
        return p;
    }

    private void realizarCompra() {
        try {
            Date fecha = new Date(edicion.getFecha().getTime());

            List<Integer> ids = dao.comprarEntradas(
                    edicion.getIdEvento(), fecha, nifCliente,
                    tipoEntrada.getId(), cantidad
            );

            dao.salirDeListaEspera(edicion.getIdEvento(), fecha, nifCliente);

            if (origen != null) origen.detenerActualizacion();

            new PantallaConfirmacionCompra(ids, cantidad, tipoEntrada.getPrecio())
                    .setVisible(true);

            dispose();

        } catch (SQLException e) {
            JOptionPane.showMessageDialog(this,
                    "Error al realizar la compra: " + e.getMessage(),
                    "Error",
                    JOptionPane.ERROR_MESSAGE);
        }
    }

    private void cancelar() {
        if (origen != null) origen.setVisible(true);
        dispose();
    }

    private void estilizarBoton(JButton btn) {
        btn.setBackground(new Color(30, 90, 180));
        btn.setForeground(Color.WHITE);
        btn.setFocusPainted(false);
    }

    private int addRow(JPanel p, GridBagConstraints g, int fila,
                        String etiqueta, JComponent campo) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        p.add(new JLabel(etiqueta), g);
        g.gridx = 1;
        p.add(campo, g);
        return fila + 1;
    }
}
