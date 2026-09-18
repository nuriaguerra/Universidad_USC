package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import java.awt.*;
import java.sql.SQLException;

/**
 * Pantalla de creación de cuenta (Transacción T1).
 * Registra usuario base y asigna roles seleccionados.
 */
public class PantallaRegistro extends JFrame {

    private final DAOUsuario dao;

    private JTextField txtNif, txtNombre, txtApellidos, txtCorreo, txtTelefono;
    private JPasswordField txtPassword;
    private JCheckBox chkCliente, chkAdmin, chkArtista;
    private JTextField txtNombreArtistico, txtGenero;

    public PantallaRegistro(baseDatos.DAOUsuario dao) {
        this.dao = dao;
        initUI();
    }

    private void initUI() {
        setTitle("Crear cuenta – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(480, 520);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(15, 25, 15, 25));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(4, 5, 4, 5);
        g.fill = GridBagConstraints.HORIZONTAL;

        JLabel titulo = new JLabel("Creación de cuenta", SwingConstants.LEFT);
        titulo.setFont(new Font("SansSerif", Font.BOLD, 17));
        titulo.setForeground(new Color(20, 50, 120));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(titulo, g);

        // Campos básicos
        g.gridwidth = 1;
        int fila = 1;
        fila = addField(panel, g, fila, "Nombre:", txtNombre = new JTextField(16));
        fila = addField(panel, g, fila, "Apellidos:", txtApellidos = new JTextField(16));
        fila = addField(panel, g, fila, "Email:", txtCorreo = new JTextField(16));
        fila = addField(panel, g, fila, "NIF:", txtNif = new JTextField(10));
        fila = addField(panel, g, fila, "Contraseña:", txtPassword = new JPasswordField(16));
        fila = addField(panel, g, fila, "Teléfono:", txtTelefono = new JTextField(12));

        // Roles
        JLabel lblRoles = new JLabel("Tipo:");
        g.gridx = 0; g.gridy = fila;
        panel.add(lblRoles, g);

        JPanel pnlRoles = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 0));
        pnlRoles.setBackground(Color.WHITE);
        chkCliente = new JCheckBox("Cliente");
        chkAdmin   = new JCheckBox("Administrador");
        chkArtista = new JCheckBox("Artista");
        pnlRoles.add(chkCliente);
        pnlRoles.add(chkAdmin);
        pnlRoles.add(chkArtista);
        g.gridx = 1; g.gridy = fila++;
        panel.add(pnlRoles, g);

        // Campos artista (ocultos inicialmente)
        JLabel lblNomArt = new JLabel("Nombre artístico:");
        txtNombreArtistico = new JTextField(16);
        JLabel lblGenero   = new JLabel("Géneros musicales:");
        txtGenero          = new JTextField(16);

        g.gridx = 0; g.gridy = fila;
        panel.add(lblNomArt, g);
        g.gridx = 1;
        panel.add(txtNombreArtistico, g);
        fila++;
        g.gridx = 0; g.gridy = fila;
        panel.add(lblGenero, g);
        g.gridx = 1;
        panel.add(txtGenero, g);
        fila++;

        // Ocultar campos artista hasta que se marque el check
        lblNomArt.setVisible(false);
        txtNombreArtistico.setVisible(false);
        lblGenero.setVisible(false);
        txtGenero.setVisible(false);

        chkArtista.addActionListener(e -> {
            boolean vis = chkArtista.isSelected();
            lblNomArt.setVisible(vis);
            txtNombreArtistico.setVisible(vis);
            lblGenero.setVisible(vis);
            txtGenero.setVisible(vis);
            revalidate();
        });

        // Mensaje de error
        JLabel lblError = new JLabel(" ");
        lblError.setForeground(Color.RED);
        lblError.setFont(new Font("SansSerif", Font.ITALIC, 11));
        g.gridx = 0; g.gridy = fila++; g.gridwidth = 2;
        panel.add(lblError, g);

        // Botones
        JButton btnCancelar = new JButton("Cancelar");
        JButton btnCrear    = new JButton("Crear");
        btnCrear.setBackground(new Color(30, 90, 180));
        btnCrear.setForeground(Color.WHITE);
        btnCrear.setFocusPainted(false);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnCancelar);
        pnlBtns.add(btnCrear);
        g.gridy = fila; g.gridwidth = 2;
        panel.add(pnlBtns, g);

        btnCancelar.addActionListener(e -> {
            new PantallaInicio().setVisible(true);
            dispose();
        });

        btnCrear.addActionListener(e -> registrar(lblError));

        JScrollPane scroll = new JScrollPane(panel);
        scroll.setBorder(null);
        add(scroll);
    }

    private void registrar(JLabel lblError) {
        String nif      = txtNif.getText().trim();
        String nombre   = txtNombre.getText().trim();
        String apellidos = txtApellidos.getText().trim();
        String correo   = txtCorreo.getText().trim();
        String pwd      = new String(txtPassword.getPassword());
        String telefono = txtTelefono.getText().trim();

        if (nif.isBlank() || nombre.isBlank() || apellidos.isBlank() ||
            correo.isBlank() || pwd.isBlank()) {
            lblError.setText("Rellene todos los campos obligatorios.");
            return;
        }

        try {
            if (dao.existeNIF(nif)) {
                lblError.setText("Un usuario con ese NIF ya ha sido registrado.");
                return;
            }
            if (dao.existeCorreo(correo)) {
                lblError.setText("Un usuario con ese correo ya ha sido registrado.");
                return;
            }
            if (chkArtista.isSelected()) {
                String nomArt = txtNombreArtistico.getText().trim();
                if (nomArt.isBlank()) { lblError.setText("Indique el nombre artístico."); return; }
                if (dao.existeNombreArtistico(nomArt)) {
                    lblError.setText("Nombre artístico ya existente.");
                    return;
                }
            }

            // Registrar usuario base
            dao.registrarUsuario(nif, nombre, apellidos, correo, pwd, telefono);

            // Asignar roles
            if (chkCliente.isSelected())  dao.asignarRolCliente(nif);
            if (chkAdmin.isSelected())    dao.asignarRolAdministrador(nif);
            if (chkArtista.isSelected()) {
                dao.asignarRolArtista(nif,
                    txtNombreArtistico.getText().trim(),
                    txtGenero.getText().trim());
            }

            JOptionPane.showMessageDialog(this,
                "Cuenta creada correctamente. Ya puedes iniciar sesión.",
                "Registro exitoso", JOptionPane.INFORMATION_MESSAGE);
            new PantallaInicio().setVisible(true);
            dispose();

        } catch (SQLException ex) {
            lblError.setText("Error: " + ex.getMessage());
        }
    }

    private int addField(JPanel p, GridBagConstraints g, int fila,
                          String etiqueta, JComponent campo) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        p.add(new JLabel(etiqueta), g);
        g.gridx = 1;
        p.add(campo, g);
        return fila + 1;
    }
}
