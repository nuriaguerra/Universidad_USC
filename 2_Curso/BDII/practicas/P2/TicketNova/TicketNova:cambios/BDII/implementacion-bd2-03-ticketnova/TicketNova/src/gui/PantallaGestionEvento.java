package gui;

import baseDatos.*;

import javax.swing.*;
import java.awt.*;
import java.sql.Date;
import java.util.ArrayList;
import java.util.List;

/**
 * Ventana de gestión de eventos (T4, T7).
 * Si idEvento == -1 → crear nuevo evento.
 * Si idEvento > 0   → editar evento existente.
 *
 * Contiene tres pestañas: Evento, Categorías, Ediciones.
 */
public class PantallaGestionEvento extends JFrame {

    private final int     idEvento;
    private final String  nifAdmin;
    private final PantallaMenuPrincipal origen;
    private final DAOEvento daoEvento;
    private final DAOEdicion daoEdicion;

    private JTextField txtNombre, txtId;
    private JTextArea  txtDescripcion;
    private JTabbedPane tabs;

    // Categorías
    private DefaultListModel<String> modelDisponibles = new DefaultListModel<>();
    private DefaultListModel<String> modelAsignadas   = new DefaultListModel<>();

    // Ediciones
    private javax.swing.table.DefaultTableModel modelEdiciones;

    public PantallaGestionEvento(int idEvento, String nifAdmin, PantallaMenuPrincipal origen, FachadaBaseDatos fbd) {
        this.idEvento = idEvento;
        this.nifAdmin = nifAdmin;
        this.origen   = origen;
        this.daoEvento  = fbd.getDaoEvento();
        this.daoEdicion = fbd.getDaoEdicion();
        initUI();
        if (idEvento > 0){
            cargarEvento();
        }
        else {
            desactivarTabs();
        }
    }

    private void initUI() {
        setTitle(idEvento <= 0 ? "Nuevo evento – TicketNova" : "Editar evento – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(640, 480);
        setLocationRelativeTo(null);

        tabs = new JTabbedPane();
        tabs.addTab("Evento",     buildTabEvento());
        tabs.addTab("Categorías", buildTabCategorias());
        tabs.addTab("Ediciones",  buildTabEdiciones());
        add(tabs);
    }

    // ── TAB EVENTO ────────────────────────────────────────────────────────────

    private JPanel buildTabEvento() {
        JPanel p = new JPanel(new GridBagLayout());
        p.setBackground(Color.WHITE);
        p.setBorder(BorderFactory.createEmptyBorder(15, 20, 15, 20));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 5, 5, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;

        txtNombre = new JTextField(20);
        txtId     = new JTextField(10);
        txtId.setEditable(false);
        txtId.setBackground(new Color(230, 230, 230));
        txtDescripcion = new JTextArea(6, 28);
        txtDescripcion.setLineWrap(true);

        g.gridx = 0; g.gridy = 0; p.add(new JLabel("Nombre:"), g);
        g.gridx = 1; p.add(txtNombre, g);
        g.gridx = 2; p.add(new JLabel("ID:"), g);
        g.gridx = 3; p.add(txtId, g);

        g.gridx = 0; g.gridy = 1; g.gridwidth = 1;
        p.add(new JLabel("Descripción:"), g);
        g.gridx = 1; g.gridwidth = 3;
        p.add(new JScrollPane(txtDescripcion), g);

        // Botones
        JButton btnAccion = new JButton(idEvento <= 0 ? "Crear" : "Guardar");
        JButton btnBorrar = new JButton("Borrar");
        estilizarBoton(btnAccion);
        btnBorrar.setEnabled(idEvento > 0);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 0));
        pnlBtns.setBackground(Color.WHITE);
        if (idEvento > 0) pnlBtns.add(btnBorrar);
        pnlBtns.add(btnAccion);
        g.gridx = 0; g.gridy = 2; g.gridwidth = 4;
        p.add(pnlBtns, g);

        btnAccion.addActionListener(e -> guardarEvento());
        btnBorrar.addActionListener(e -> borrarEvento());

        return p;
    }

    // ── TAB CATEGORÍAS ────────────────────────────────────────────────────────

    private JPanel buildTabCategorias() {
        JPanel p = new JPanel(new BorderLayout(10, 0));
        p.setBackground(Color.WHITE);
        p.setBorder(BorderFactory.createEmptyBorder(10, 15, 10, 15));

        JList<String> listDisp = new JList<>(modelDisponibles);
        JList<String> listAsig = new JList<>(modelAsignadas);

        JPanel pnlFlechas = new JPanel(new GridLayout(2, 1, 0, 8));
        pnlFlechas.setBackground(Color.WHITE);
        JButton btnAdd = new JButton("→");
        JButton btnRem = new JButton("←");
        pnlFlechas.add(btnAdd);
        pnlFlechas.add(btnRem);

        JPanel pnlLeft = new JPanel(new BorderLayout());
        pnlLeft.setBackground(Color.WHITE);
        pnlLeft.add(new JLabel("Disponibles", SwingConstants.CENTER), BorderLayout.NORTH);
        pnlLeft.add(new JScrollPane(listDisp), BorderLayout.CENTER);

        JPanel pnlRight = new JPanel(new BorderLayout());
        pnlRight.setBackground(Color.WHITE);
        pnlRight.add(new JLabel("Asignadas", SwingConstants.CENTER), BorderLayout.NORTH);
        pnlRight.add(new JScrollPane(listAsig), BorderLayout.CENTER);

        p.add(pnlLeft,  BorderLayout.WEST);
        p.add(pnlFlechas, BorderLayout.CENTER);
        p.add(pnlRight, BorderLayout.EAST);

        JButton btnGuardar = new JButton("Guardar categorías");
        estilizarBoton(btnGuardar);
        p.add(btnGuardar, BorderLayout.SOUTH);

        btnAdd.addActionListener(e -> moverEntre(listDisp, modelDisponibles, modelAsignadas));
        btnRem.addActionListener(e -> moverEntre(listAsig, modelAsignadas, modelDisponibles));

        btnGuardar.addActionListener(e -> guardarCategorias());

        // Cargar categorías disponibles
        java.util.List<String> cats = daoEvento.obtenerCategorias();
        cats.forEach(modelDisponibles::addElement);

        return p;
    }

    // ── TAB EDICIONES ─────────────────────────────────────────────────────────

    private JPanel buildTabEdiciones() {
        JPanel p = new JPanel(new BorderLayout(0, 8));
        p.setBackground(Color.WHITE);
        p.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));

        String[] cols = {"Fecha", "Aforo", "Local (id)", "Admin NIF"};
        modelEdiciones = new javax.swing.table.DefaultTableModel(cols, 0);
        JTable tabla = new JTable(modelEdiciones);
        tabla.setRowHeight(22);
        p.add(new JScrollPane(tabla), BorderLayout.CENTER);

        JButton btnAnadir  = new JButton("Añadir");
        JButton btnBorrar  = new JButton("Borrar");
        JButton btnGuardar = new JButton("Guardar");
        estilizarBoton(btnGuardar);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnBorrar);
        pnlBtns.add(btnAnadir);
        pnlBtns.add(Box.createHorizontalStrut(100));
        pnlBtns.add(btnGuardar);
        p.add(pnlBtns, BorderLayout.SOUTH);

        btnAnadir.addActionListener(e ->
            modelEdiciones.addRow(new Object[]{"YYYY-MM-DD", 100, 1, nifAdmin}));

        btnBorrar.addActionListener(e -> {
            int fila = tabla.getSelectedRow();
            if (fila >= 0) borrarEdicion(fila, tabla);
        });

        btnGuardar.addActionListener(e -> guardarEdiciones(tabla));

        return p;
    }

    // ── ACCIONES ──────────────────────────────────────────────────────────────

    private void guardarEvento() {
        String nombre = txtNombre.getText().trim();
        String desc   = txtDescripcion.getText().trim();
        if (nombre.isBlank()) {
            JOptionPane.showMessageDialog(this, "El nombre es obligatorio.");
            return;
        }
        if (idEvento <= 0) {
            int nuevoId = daoEvento.crearEvento(nombre, desc, new ArrayList<>());
            txtId.setText(String.valueOf(nuevoId));
            tabs.setEnabledAt(1, true);
            tabs.setEnabledAt(2, true);
            JOptionPane.showMessageDialog(this,
                    "Evento creado con ID: " + nuevoId);
        } else {
            daoEvento.editarEvento(idEvento, nombre, desc);
            JOptionPane.showMessageDialog(this, "Evento actualizado.");
        }
        if (origen != null) origen.buscarEventos();
    }

    private void borrarEvento() {
        int confirm = JOptionPane.showConfirmDialog(this,
            "¿Seguro que deseas borrar este evento?", "Confirmar borrado",
            JOptionPane.YES_NO_OPTION);
        if (confirm != JOptionPane.YES_OPTION) return;
        daoEvento.borrarEvento(idEvento);
        JOptionPane.showMessageDialog(this, "Evento borrado.");
        if (origen != null) origen.buscarEventos();
        dispose();
    }

    private void guardarCategorias() {
        int id = obtenerIdActual();
        if (id <= 0) { JOptionPane.showMessageDialog(this, "Guarda el evento primero."); return; }
        List<String> asignadas = new ArrayList<>();
        for (int i = 0; i < modelAsignadas.size(); i++) asignadas.add(modelAsignadas.get(i));
        daoEvento.actualizarCategorias(id, asignadas);
        JOptionPane.showMessageDialog(this, "Categorías actualizadas.");
    }

    private void guardarEdiciones(JTable tabla) {
        int id = obtenerIdActual();
        if (id <= 0) { JOptionPane.showMessageDialog(this, "Guarda el evento primero."); return; }

        // Guardar cada fila nueva (las que no tienen fecha válida se ignoran)
        for (int i = 0; i < modelEdiciones.getRowCount(); i++) {
            try {
                String fechaStr = (String) modelEdiciones.getValueAt(i, 0);
                int aforo = Integer.parseInt(modelEdiciones.getValueAt(i, 1).toString());
                int idLocal = Integer.parseInt(modelEdiciones.getValueAt(i, 2).toString());
                String adminNif = modelEdiciones.getValueAt(i, 3).toString();
                Date fecha = Date.valueOf(fechaStr);
                daoEvento.crearEdicion(id, fecha, aforo, idLocal, adminNif);
            } catch (Exception ex) {
                JOptionPane.showMessageDialog(this,
                    "Fila " + (i + 1) + ": " + ex.getMessage(),
                    "Error en edición", JOptionPane.ERROR_MESSAGE);
            }
        }
        JOptionPane.showMessageDialog(this, "Ediciones procesadas.");
        if (origen != null) origen.buscarEventos();
    }

    private void borrarEdicion(int fila, JTable tabla) {
        int id = obtenerIdActual();
        if (id <= 0) return;
        try {
            String fechaStr = (String) modelEdiciones.getValueAt(fila, 0);
            Date fecha = Date.valueOf(fechaStr);
            daoEdicion.borrarEdicion(id, fecha);
            modelEdiciones.removeRow(fila);
        } catch (Exception ex) {
            JOptionPane.showMessageDialog(this, ex.getMessage(),
                "No se puede borrar", JOptionPane.WARNING_MESSAGE);
        }
    }

    private void cargarEvento() {
        // En un proyecto completo cargaríamos los datos del evento por id.
        // Por simplicidad dejamos los campos listos para editar manualmente.
        txtId.setText(String.valueOf(idEvento));
        tabs.setEnabledAt(1, true);
        tabs.setEnabledAt(2, true);
        
        // Cargar datos reales del evento desde la BD
        aplicacion.Evento ev = daoEvento.obtenerEventoPorId(idEvento);
        if (ev != null) {
            txtNombre.setText(ev.getNombre());
            txtDescripcion.setText(ev.getDescripcion() != null ? ev.getDescripcion() : "");
        }

        // Cargar ediciones existentes en la tabla
        java.util.List<aplicacion.Edicion> eds = daoEdicion.buscarPorEvento(idEvento);
        for (aplicacion.Edicion ed : eds) {
            modelEdiciones.addRow(new Object[]{
                ed.getFecha().toString(),
                ed.getAforo(),
                ed.getIdLocal(),
                nifAdmin
            });
        }

        // Cargar categorías asignadas
        java.util.List<String> cats = daoEvento.obtenerCategoriasDeEvento(idEvento);
        cats.forEach(modelAsignadas::addElement);
    }

    private void desactivarTabs() {
        tabs.setEnabledAt(1, false);
        tabs.setEnabledAt(2, false);
    }

    private int obtenerIdActual() {
        try { return Integer.parseInt(txtId.getText().trim()); }
        catch (NumberFormatException e) { return -1; }
    }

    private void moverEntre(JList<String> origen,
                             DefaultListModel<String> modelOrigen,
                             DefaultListModel<String> modelDestino) {
        List<String> sel = origen.getSelectedValuesList();
        for (String s : sel) {
            modelOrigen.removeElement(s);
            modelDestino.addElement(s);
        }
    }

    private void estilizarBoton(JButton btn) {
        btn.setBackground(new Color(30, 90, 180));
        btn.setForeground(Color.WHITE);
        btn.setFocusPainted(false);
    }
}
