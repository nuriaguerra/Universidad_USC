package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import java.awt.*;
import java.util.List;

/**
 * Muestra la información de una edición de un evento.
 * Desde aquí se puede ir a Comprar Entradas o al Merchandising.
 */
public class PantallaInfoEdicion extends JFrame {

    private final Edicion edicion;
    private final String nifCliente;
    private final List<String> roles;

    public PantallaInfoEdicion(Edicion edicion, String nifCliente, List<String> roles) {
        this.edicion    = edicion;
        this.nifCliente = nifCliente;
        this.roles      = roles;
        initUI();
    }

    private void initUI() {
        setTitle("Información del evento – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(480, 360);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBorder(BorderFactory.createEmptyBorder(18, 22, 18, 22));
        panel.setBackground(Color.WHITE);
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 6, 5, 6);
        g.fill   = GridBagConstraints.HORIZONTAL;
        g.anchor = GridBagConstraints.WEST;

        // Título del evento
        JLabel lblTitulo = new JLabel(edicion.getNombreEvento());
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 20));
        lblTitulo.setForeground(new Color(20, 50, 120));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(lblTitulo, g);

        g.gridwidth = 1;
        addInfo(panel, g, 1, "Fecha:",        edicion.getFecha() != null ? edicion.getFecha().toString() : "-");
        addInfo(panel, g, 2, "Localización:", edicion.getDireccionLocal() != null ? edicion.getDireccionLocal() : "-");
        addInfo(panel, g, 3, "Aforo:",        String.valueOf(edicion.getAforoDisponible()) + " plazas disponibles");

        JLabel lblInfo = new JLabel("Información adicional:");
        lblInfo.setFont(new Font("SansSerif", Font.ITALIC, 11));
        lblInfo.setForeground(Color.GRAY);
        g.gridy = 4; g.gridx = 0; g.gridwidth = 2;
        panel.add(lblInfo, g);

        JTextArea txtInfo = new JTextArea("(Sin descripción adicional disponible)");
        txtInfo.setEditable(false);
        txtInfo.setRows(3);
        txtInfo.setFont(new Font("SansSerif", Font.PLAIN, 11));
        txtInfo.setBackground(new Color(245, 247, 252));
        txtInfo.setBorder(BorderFactory.createLineBorder(Color.LIGHT_GRAY));
        g.gridy = 5; g.gridwidth = 2;
        panel.add(new JScrollPane(txtInfo), g);

        // Botones inferiores
        JButton btnMerch   = new JButton("Ir al merchandising");
        JButton btnComprar = new JButton("Comprar entradas");
        btnComprar.setBackground(new Color(30, 90, 180));
        btnComprar.setForeground(Color.WHITE);
        btnComprar.setFocusPainted(false);

        // Solo clientes pueden comprar
        btnComprar.setEnabled(roles.contains("cliente"));

        btnMerch.addActionListener(e ->
            new PantallaMerchandising(nifCliente).setVisible(true));

        btnComprar.addActionListener(e -> {
            new PantallaCompraEntrada(nifCliente, edicion).setVisible(true);
            dispose();
        });

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnMerch);
        pnlBtns.add(btnComprar);
        g.gridy = 6; g.gridwidth = 2;
        panel.add(pnlBtns, g);

        add(panel);
    }

    private void addInfo(JPanel p, GridBagConstraints g, int fila,
                          String etiqueta, String valor) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        JLabel lbl = new JLabel(etiqueta);
        lbl.setFont(new Font("SansSerif", Font.BOLD, 12));
        p.add(lbl, g);
        g.gridx = 1;
        p.add(new JLabel(valor), g);
    }
}
