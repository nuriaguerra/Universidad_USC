package gui;

import dao.EventoDAO;
import model.Edicion;
import model.Usuario;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.math.BigDecimal;
import java.sql.Date;
import java.sql.SQLException;
import java.util.List;

/**
 * Menú principal de la aplicación.
 * Permite buscar eventos (T13) y acceder a las funciones según rol.
 */
public class PantallaMenuPrincipal extends JFrame {

    private final Usuario usuario;
    private final List<String> roles;
    private final EventoDAO eventoDAO = new EventoDAO();

    private JTable tablaEventos;
    private DefaultTableModel modelo;
    private List<Edicion> ediciones;

    private JTextField txtNombre, txtArtista;
    private JComboBox<String> cmbCategoria;
    private JTextField txtPrecioMax;

    public PantallaMenuPrincipal(Usuario usuario, List<String> roles) {
        this.usuario = usuario;
        this.roles   = roles;
        initUI();
        cargarCategorias();
        buscarEventos();
    }

    private void initUI() {
        setTitle("TicketNova – " + usuario.getNombreCompleto());
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(900, 560);
        setLocationRelativeTo(null);

        // ── Menú superior ────────────────────────────────────────────────────
        JMenuBar menuBar = new JMenuBar();
        JMenu mnuAdmin = new JMenu("Administración");
        JMenu mnuPatr  = new JMenu("Gestión patrocinadores");
        JMenu mnuMerch = new JMenu("Gestión merchandising");
        JMenu mnuVal   = new JMenu("Valoración de la aplicación");

        if (roles.contains("administrador")) {
            JMenuItem itmLocales  = new JMenuItem("Búsqueda de locales");
            JMenuItem itmPatr     = new JMenuItem("Gestión de patrocinadores");
            itmLocales.addActionListener(e ->
                JOptionPane.showMessageDialog(this, "Funcionalidad del otro grupo."));
            itmPatr.addActionListener(e ->
                JOptionPane.showMessageDialog(this, "Funcionalidad del otro grupo."));
            mnuAdmin.add(itmLocales);
            mnuPatr.add(itmPatr);
        }

        if (roles.contains("artista") || roles.contains("administrador")) {
            JMenuItem itmMerch = new JMenuItem("Gestionar productos");
            itmMerch.addActionListener(e ->
                new PantallaMerchandasing(usuario.getNif()).setVisible(true));
            mnuMerch.add(itmMerch);
        }

        JMenuItem itmVal = new JMenuItem("Hacer valoración");
        itmVal.addActionListener(e ->
            JOptionPane.showMessageDialog(this, "Funcionalidad del otro grupo."));
        mnuVal.add(itmVal);

        menuBar.add(mnuAdmin);
        menuBar.add(mnuPatr);
        menuBar.add(mnuMerch);
        menuBar.add(mnuVal);
        setJMenuBar(menuBar);

        // ── Panel central ─────────────────────────────────────────────────────
        JPanel pnlCentral = new JPanel(new BorderLayout(10, 0));
        pnlCentral.setBorder(BorderFactory.createEmptyBorder(10, 12, 10, 12));

        // Tabla de eventos
        String[] cols = {"Evento", "Fecha", "Dirección", "Aforo disponible"};
        modelo = new DefaultTableModel(cols, 0) {
            @Override public boolean isCellEditable(int r, int c) { return false; }
        };
        tablaEventos = new JTable(modelo);
        tablaEventos.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);
        tablaEventos.getTableHeader().setReorderingAllowed(false);
        tablaEventos.setRowHeight(22);
        JScrollPane scroll = new JScrollPane(tablaEventos);
        scroll.setPreferredSize(new Dimension(520, 380));
        pnlCentral.add(scroll, BorderLayout.CENTER);

        // Panel de búsqueda (derecha)
        JPanel pnlBusqueda = new JPanel(new GridBagLayout());
        pnlBusqueda.setBackground(new Color(245, 247, 252));
        pnlBusqueda.setBorder(BorderFactory.createTitledBorder("Búsqueda"));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(4, 6, 4, 6);
        g.fill = GridBagConstraints.HORIZONTAL;
        g.anchor = GridBagConstraints.WEST;

        txtNombre   = new JTextField(14);
        cmbCategoria = new JComboBox<>();
        txtArtista  = new JTextField(14);
        txtPrecioMax = new JTextField(8);

        int f = 0;
        addBusquedaField(pnlBusqueda, g, f++, "Nombre:", txtNombre);
        g.gridy = f; g.gridx = 0; pnlBusqueda.add(new JLabel("Categoría:"), g);
        g.gridx = 1; pnlBusqueda.add(cmbCategoria, g); f++;
        addBusquedaField(pnlBusqueda, g, f++, "Artista:", txtArtista);
        addBusquedaField(pnlBusqueda, g, f++, "Precio máx.:", txtPrecioMax);

        JButton btnBuscar = new JButton("Buscar");
        btnBuscar.setBackground(new Color(30, 90, 180));
        btnBuscar.setForeground(Color.WHITE);
        btnBuscar.setFocusPainted(false);
        g.gridy = f; g.gridx = 0; g.gridwidth = 2;
        pnlBusqueda.add(btnBuscar, g);

        pnlBusqueda.setPreferredSize(new Dimension(240, 300));
        pnlCentral.add(pnlBusqueda, BorderLayout.EAST);

        add(pnlCentral, BorderLayout.CENTER);

        // ── Panel inferior con botones de acción ──────────────────────────────
        JPanel pnlInferior = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 6));

        JButton btnCrear  = new JButton("Crear evento");
        JButton btnEditar = new JButton("Editar evento");
        JButton btnIr     = new JButton("Ir al evento");

        btnCrear.setEnabled(roles.contains("administrador"));
        btnEditar.setEnabled(false);
        btnIr.setEnabled(false);

        tablaEventos.getSelectionModel().addListSelectionListener(e -> {
            boolean sel = tablaEventos.getSelectedRow() >= 0;
            btnEditar.setEnabled(sel && roles.contains("administrador"));
            btnIr.setEnabled(sel);
        });

        btnCrear.addActionListener(e ->
            new PantallaGestionEvento(-1, usuario.getNif(), this).setVisible(true));

        btnEditar.addActionListener(e -> {
            int fila = tablaEventos.getSelectedRow();
            if (fila >= 0) {
                Edicion ed = ediciones.get(fila);
                new PantallaGestionEvento(ed.getIdEvento(), usuario.getNif(), this).setVisible(true);
            }
        });

        btnIr.addActionListener(e -> {
            int fila = tablaEventos.getSelectedRow();
            if (fila >= 0) {
                Edicion ed = ediciones.get(fila);
                new PantallaInfoEdicion(ed, usuario.getNif(), roles).setVisible(true);
            }
        });

        pnlInferior.add(btnCrear);
        pnlInferior.add(btnEditar);

        JPanel pnlDerecha = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 6));
        pnlDerecha.add(btnIr);

        JPanel pnlSur = new JPanel(new BorderLayout());
        pnlSur.add(pnlInferior, BorderLayout.WEST);
        pnlSur.add(pnlDerecha, BorderLayout.EAST);
        add(pnlSur, BorderLayout.SOUTH);

        // Label de bienvenida
        JLabel lblBienvenida = new JLabel("  Bienvenido/a, " + usuario.getNombreCompleto() +
            "  |  Roles: " + String.join(", ", roles));
        lblBienvenida.setFont(new Font("SansSerif", Font.ITALIC, 11));
        lblBienvenida.setForeground(Color.GRAY);
        add(lblBienvenida, BorderLayout.NORTH);

        btnBuscar.addActionListener(e -> buscarEventos());
    }

    private void cargarCategorias() {
        try {
            List<String> cats = eventoDAO.obtenerCategorias();
            cmbCategoria.addItem("(todas)");
            cats.forEach(cmbCategoria::addItem);
        } catch (SQLException ex) {
            // No crítico: simplemente no filtra por categoría
        }
    }

    public void buscarEventos() {
        String nombre = txtNombre.getText().trim();
        String artista = txtArtista.getText().trim();
        String cat = (String) cmbCategoria.getSelectedItem();
        if ("(todas)".equals(cat)) cat = null;
        BigDecimal precio = null;
        try {
            String pStr = txtPrecioMax.getText().trim();
            if (!pStr.isBlank()) precio = new BigDecimal(pStr);
        } catch (NumberFormatException ignored) {}

        try {
            ediciones = eventoDAO.buscarEdiciones(
                nombre.isBlank() ? null : nombre,
                cat,
                artista.isBlank() ? null : artista,
                null,
                precio
            );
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
                "Error al buscar eventos: " + ex.getMessage(),
                "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void addBusquedaField(JPanel p, GridBagConstraints g, int fila,
                                   String etiqueta, JComponent campo) {
        g.gridy = fila; g.gridx = 0; g.gridwidth = 1;
        p.add(new JLabel(etiqueta), g);
        g.gridx = 1;
        p.add(campo, g);
    }
}
