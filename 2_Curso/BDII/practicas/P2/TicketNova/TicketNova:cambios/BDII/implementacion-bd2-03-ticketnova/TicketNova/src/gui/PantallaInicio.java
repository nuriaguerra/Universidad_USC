package gui;

import baseDatos.*;
import javax.swing.*;
import java.awt.*;

/**
 * Pantalla inicial de TicketNova.
 * Permite elegir entre iniciar sesión o crear una cuenta.
 */
public class PantallaInicio extends JFrame {
    
    private final FachadaBaseDatos fbd;

    public PantallaInicio(FachadaBaseDatos fbd) {
        this.fbd = fbd; // guarda la referencia
        initUI();
    }

    private void initUI() {
        setTitle("TicketNova");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(380, 260);
        setLocationRelativeTo(null);
        setResizable(false);

        // Panel principal con fondo degradado
        JPanel panel = new JPanel(new GridBagLayout()) {
            @Override
            protected void paintComponent(Graphics g) {
                super.paintComponent(g);
                Graphics2D g2 = (Graphics2D) g;
                g2.setPaint(new GradientPaint(0, 0, new Color(10, 25, 80),
                                               0, getHeight(), new Color(30, 90, 180)));
                g2.fillRect(0, 0, getWidth(), getHeight());
            }
        };

        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(10, 20, 10, 20);
        gbc.fill = GridBagConstraints.HORIZONTAL;

        // Logo / título
        JLabel lblTitulo = new JLabel("TicketNova", SwingConstants.CENTER);
        lblTitulo.setFont(new Font("Serif", Font.BOLD, 36));
        lblTitulo.setForeground(Color.WHITE);
        gbc.gridx = 0; gbc.gridy = 0; gbc.gridwidth = 2;
        panel.add(lblTitulo, gbc);

        // Subtítulo
        JLabel lblSub = new JLabel("Sistema de gestión de eventos", SwingConstants.CENTER);
        lblSub.setFont(new Font("SansSerif", Font.PLAIN, 12));
        lblSub.setForeground(new Color(180, 200, 255));
        gbc.gridy = 1;
        panel.add(lblSub, gbc);

        // Separador
        gbc.gridy = 2;
        panel.add(Box.createVerticalStrut(10), gbc);

        // Botón Iniciar sesión
        JButton btnLogin = crearBoton("Iniciar sesión", new Color(255, 255, 255), new Color(30, 90, 180));
        gbc.gridy = 3; gbc.gridwidth = 2;
        panel.add(btnLogin, gbc);

        // Botón Crear cuenta
        JButton btnRegistro = crearBoton("Crear cuenta", new Color(30, 90, 180), Color.WHITE);
        gbc.gridy = 4;
        panel.add(btnRegistro, gbc);

        btnLogin.addActionListener(e -> {
            new PantallaLogin(fbd.getDaoUsuario(), fbd).setVisible(true);
            dispose();
        });

        // Botón registro:
        btnRegistro.addActionListener(e -> {
            new PantallaRegistro(fbd.getDaoUsuario()).setVisible(true);
            dispose();
        });

        add(panel);
    }

    private JButton crearBoton(String texto, Color fg, Color bg) {
        JButton btn = new JButton(texto);
        btn.setFont(new Font("SansSerif", Font.BOLD, 14));
        btn.setForeground(fg);
        btn.setBackground(bg);
        btn.setFocusPainted(false);
        btn.setBorderPainted(bg.equals(Color.WHITE));
        btn.setCursor(Cursor.getPredefinedCursor(Cursor.HAND_CURSOR));
        btn.setPreferredSize(new Dimension(280, 40));
        return btn;
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new PantallaInicio().setVisible(true));
    }
}
