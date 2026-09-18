package gui;

import javax.swing.*;
import java.awt.*;
import java.math.BigDecimal;
import java.util.List;

/**
 * Pantalla de confirmación de compra (T14).
 * Muestra el identificador de compra, número de entradas y precio total.
 */
public class PantallaConfirmacionCompra extends JFrame {

    public PantallaConfirmacionCompra(List<Integer> idsCompra, int cantidad, BigDecimal precioUnit) {
        initUI(idsCompra, cantidad, precioUnit);
    }

    private void initUI(List<Integer> ids, int cantidad, BigDecimal precioUnit) {
        setTitle("Compra realizada – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(380, 280);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(20, 30, 20, 30));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(8, 5, 8, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;
        g.anchor = GridBagConstraints.CENTER;

        // Icono de éxito
        JLabel lblIcono = new JLabel("✓", SwingConstants.CENTER);
        lblIcono.setFont(new Font("SansSerif", Font.BOLD, 40));
        lblIcono.setForeground(new Color(0, 160, 0));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(lblIcono, g);

        JLabel lblTitulo = new JLabel("¡Compra realizada correctamente!", SwingConstants.CENTER);
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 14));
        lblTitulo.setForeground(new Color(20, 50, 120));
        g.gridy = 1;
        panel.add(lblTitulo, g);

        // Detalles
        g.gridwidth = 1;
        String idsStr = ids.stream().map(String::valueOf)
                           .reduce((a, b) -> a + ", " + b).orElse("—");
        addDetalle(panel, g, 2, "Identificador de compra:", idsStr);
        addDetalle(panel, g, 3, "Nº entradas:", String.valueOf(cantidad));
        BigDecimal total = precioUnit.multiply(BigDecimal.valueOf(cantidad));
        addDetalle(panel, g, 4, "Precio total:", total + " €");

        JButton btnCerrar = new JButton("Cerrar");
        btnCerrar.setBackground(new Color(30, 90, 180));
        btnCerrar.setForeground(Color.WHITE);
        btnCerrar.setFocusPainted(false);
        g.gridx = 0; g.gridy = 5; g.gridwidth = 2;
        panel.add(btnCerrar, g);

        btnCerrar.addActionListener(e -> dispose());

        add(panel);
    }

    private void addDetalle(JPanel p, GridBagConstraints g, int fila,
                             String etiq, String valor) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        JLabel lbl = new JLabel(etiq);
        lbl.setFont(new Font("SansSerif", Font.BOLD, 12));
        p.add(lbl, g);
        g.gridx = 1;
        p.add(new JLabel(valor), g);
    }
}
