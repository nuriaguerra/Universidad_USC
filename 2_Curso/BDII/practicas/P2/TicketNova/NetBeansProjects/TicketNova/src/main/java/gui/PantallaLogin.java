package gui;

import dao.UsuarioDAO;
import model.Usuario;

import javax.swing.*;
import java.awt.*;
import java.sql.SQLException;
import java.util.List;

/**
 * Pantalla de inicio de sesión (Transacción T2).
 */
public class PantallaLogin extends JFrame {

    private final UsuarioDAO dao = new UsuarioDAO();
    private JTextField txtCorreo;
    private JPasswordField txtPassword;

    public PantallaLogin() {
        initUI();
    }

    private void initUI() {
        setTitle("Iniciar sesión – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(400, 280);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(new Color(245, 247, 252));
        panel.setBorder(BorderFactory.createEmptyBorder(20, 30, 20, 30));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(6, 5, 6, 5);
        g.fill = GridBagConstraints.HORIZONTAL;

        JLabel titulo = new JLabel("Inicie sesión:", SwingConstants.LEFT);
        titulo.setFont(new Font("SansSerif", Font.BOLD, 18));
        titulo.setForeground(new Color(20, 50, 120));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(titulo, g);

        g.gridy = 1; g.gridwidth = 1;
        panel.add(new JLabel("Email:"), g);
        txtCorreo = new JTextField(18);
        g.gridx = 1;
        panel.add(txtCorreo, g);

        g.gridx = 0; g.gridy = 2;
        panel.add(new JLabel("Contraseña:"), g);
        txtPassword = new JPasswordField(18);
        g.gridx = 1;
        panel.add(txtPassword, g);

        // Botones
        JButton btnCancelar = new JButton("Cancelar");
        JButton btnContinuar = new JButton("Continuar");
        btnContinuar.setBackground(new Color(30, 90, 180));
        btnContinuar.setForeground(Color.WHITE);
        btnContinuar.setFocusPainted(false);

        JPanel pnlBotones = new JPanel(new FlowLayout(FlowLayout.RIGHT, 5, 0));
        pnlBotones.setBackground(new Color(245, 247, 252));
        pnlBotones.add(btnCancelar);
        pnlBotones.add(btnContinuar);
        g.gridx = 0; g.gridy = 3; g.gridwidth = 2;
        panel.add(pnlBotones, g);

        // Mensaje de error (oculto inicialmente)
        JLabel lblError = new JLabel("Datos incorrectos. Inténtelo de nuevo.");
        lblError.setForeground(Color.RED);
        lblError.setFont(new Font("SansSerif", Font.ITALIC, 11));
        lblError.setVisible(false);
        g.gridy = 4;
        panel.add(lblError, g);

        // Acciones
        btnCancelar.addActionListener(e -> {
            new PantallaInicio().setVisible(true);
            dispose();
        });

        btnContinuar.addActionListener(e -> intentarLogin(lblError));
        txtPassword.addActionListener(e -> intentarLogin(lblError));

        add(panel);
    }

    private void intentarLogin(JLabel lblError) {
        String correo = txtCorreo.getText().trim();
        String pwd = new String(txtPassword.getPassword());

        if (correo.isBlank() || pwd.isBlank()) {
            lblError.setText("Rellene todos los campos.");
            lblError.setVisible(true);
            return;
        }

        try {
            Usuario u = dao.autenticar(correo, pwd);
            if (u == null) {
                lblError.setText("Datos incorrectos. Inténtelo de nuevo.");
                lblError.setVisible(true);
                txtPassword.setText("");
            } else {
                List<String> roles = dao.obtenerRoles(u.getNif());
                abrirMenuPrincipal(u, roles);
                dispose();
            }
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error de conexión: " + ex.getMessage(), "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void abrirMenuPrincipal(Usuario usuario, List<String> roles) {
        new PantallaMenuPrincipal(usuario, roles).setVisible(true);
    }
}
