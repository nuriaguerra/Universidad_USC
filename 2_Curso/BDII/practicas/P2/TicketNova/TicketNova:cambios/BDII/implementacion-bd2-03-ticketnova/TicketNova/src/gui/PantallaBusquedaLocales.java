/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gui;
import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.util.List;

/**
 *
 * @author alumnogreibd
 */
public class PantallaBusquedaLocales extends JFrame {
    
    private final DAOLocal dao;

    // Tabla de resultados
    private JTable tabla;
    private DefaultTableModel modelo;
    // Lista en memoria para saber qué local corresponde a cada fila
    private List<Local> locales;

    // Campos de filtro
    private JTextField txtFiltroNombre;
    private JTextField txtFiltroDireccion;

    public PantallaBusquedaLocales(DAOLocal dao) {
        this.dao = dao;
        initUI();
        cargarLocales("", ""); // carga inicial sin filtros
    }

    private void initUI() {
        setTitle("Búsqueda de locales – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(700, 430);
        setLocationRelativeTo(null);

        // ── Panel principal ──────────────────────────────────────────
        JPanel panel = new JPanel(new BorderLayout(10, 8));
        panel.setBorder(BorderFactory.createEmptyBorder(10, 12, 10, 12));
        panel.setBackground(Color.WHITE);

        // ── Título ───────────────────────────────────────────────────
        JLabel lblTitulo = new JLabel("Búsqueda de local:");
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 15));
        lblTitulo.setForeground(new Color(20, 50, 120));
        panel.add(lblTitulo, BorderLayout.NORTH);

        // ── Tabla (parte central izquierda) ──────────────────────────
        // Columnas visibles: Nombre, Dirección, Teléfono, Capacidad
        // La columna ID está oculta pero en la posición 0 del modelo
        String[] columnas = {"ID", "Nombre", "Dirección", "Teléfono", "Capacidad"};
        modelo = new DefaultTableModel(columnas, 0) {
            @Override
            public boolean isCellEditable(int row, int col) {
                return false; // tabla de solo lectura
            }
        };
        tabla = new JTable(modelo);
        tabla.setRowHeight(22);
        tabla.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);
        tabla.getTableHeader().setReorderingAllowed(false);

        // Ocultar la columna ID (posición 0): el usuario no la ve
        // pero la usamos internamente para saber qué local está seleccionado
        tabla.getColumnModel().getColumn(0).setMinWidth(0);
        tabla.getColumnModel().getColumn(0).setMaxWidth(0);
        tabla.getColumnModel().getColumn(0).setWidth(0);

        JScrollPane scroll = new JScrollPane(tabla);
        scroll.setPreferredSize(new Dimension(420, 300));

        // ── Panel de filtros (parte derecha) ─────────────────────────
        JPanel pnlFiltros = new JPanel(new GridBagLayout());
        pnlFiltros.setBackground(new Color(245, 247, 252));
        pnlFiltros.setBorder(BorderFactory.createTitledBorder("Filtros"));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 6, 5, 6);
        g.fill = GridBagConstraints.HORIZONTAL;
        g.anchor = GridBagConstraints.WEST;

        txtFiltroNombre    = new JTextField(14);
        txtFiltroDireccion = new JTextField(14);

        g.gridx = 0; g.gridy = 0;
        pnlFiltros.add(new JLabel("Nombre:"), g);
        g.gridx = 1;
        pnlFiltros.add(txtFiltroNombre, g);

        g.gridx = 0; g.gridy = 1;
        pnlFiltros.add(new JLabel("Dirección:"), g);
        g.gridx = 1;
        pnlFiltros.add(txtFiltroDireccion, g);

        JButton btnBuscar = new JButton("Buscar");
        btnBuscar.setBackground(new Color(30, 90, 180));
        btnBuscar.setForeground(Color.WHITE);
        btnBuscar.setFocusPainted(false);
        g.gridx = 0; g.gridy = 2; g.gridwidth = 2;
        pnlFiltros.add(btnBuscar, g);

        pnlFiltros.setPreferredSize(new Dimension(220, 200));

        // ── Panel central: tabla + filtros ────────────────────────────
        JPanel pnlCentral = new JPanel(new BorderLayout(10, 0));
        pnlCentral.setBackground(Color.WHITE);
        pnlCentral.add(scroll, BorderLayout.CENTER);
        pnlCentral.add(pnlFiltros, BorderLayout.EAST);
        panel.add(pnlCentral, BorderLayout.CENTER);

        // ── Panel inferior con botones de acción ──────────────────────
        JPanel pnlInferior = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 5));
        pnlInferior.setBackground(Color.WHITE);

        JButton btnRegistrar = new JButton("Registrar Local");
        btnRegistrar.setBackground(new Color(30, 90, 180));
        btnRegistrar.setForeground(Color.WHITE);
        btnRegistrar.setFocusPainted(false);

        JButton btnEditar = new JButton("Editar Local");
        btnEditar.setEnabled(false); // se activa al seleccionar fila

        JButton btnEliminar = new JButton("Eliminar Local");
        btnEliminar.setEnabled(false);
        btnEliminar.setForeground(new Color(180, 0, 0));

        pnlInferior.add(btnRegistrar);
        pnlInferior.add(btnEditar);
        pnlInferior.add(btnEliminar);
        panel.add(pnlInferior, BorderLayout.SOUTH);

        add(panel);

        // ── LISTENERS ─────────────────────────────────────────────────

        // Activar botones cuando se selecciona una fila
        tabla.getSelectionModel().addListSelectionListener(e -> {
            boolean sel = tabla.getSelectedRow() >= 0;
            btnEditar.setEnabled(sel);
            btnEliminar.setEnabled(sel);
        });

        // Botón Buscar
        btnBuscar.addActionListener(e ->
            cargarLocales(
                txtFiltroNombre.getText().trim(),
                txtFiltroDireccion.getText().trim()
            )
        );

        // Enter en los campos también busca
        txtFiltroNombre.addActionListener(e -> btnBuscar.doClick());
        txtFiltroDireccion.addActionListener(e -> btnBuscar.doClick());

        // Botón Registrar Local: abre PantallaGestionLocal en modo CREAR
        btnRegistrar.addActionListener(e -> {
            PantallaGestionLocal ventana = new PantallaGestionLocal(null, dao, this);
            ventana.setVisible(true);
        });

        // Botón Editar: abre PantallaGestionLocal con el local seleccionado
        btnEditar.addActionListener(e -> {
            int fila = tabla.getSelectedRow();
            if (fila < 0) return;
            Local local = locales.get(fila);
            new PantallaGestionLocal(local, dao, this).setVisible(true);
        });

        // Botón Eliminar: pide confirmación y borra
        btnEliminar.addActionListener(e -> {
            int fila = tabla.getSelectedRow();
            if (fila < 0) return;
            Local local = locales.get(fila);
            int confirm = JOptionPane.showConfirmDialog(this,
                "¿Seguro que deseas eliminar el local \"" + local.getNombre() + "\"?\n" +
                "Solo se podrá eliminar si no tiene ediciones asignadas.",
                "Confirmar eliminación",
                JOptionPane.YES_NO_OPTION,
                JOptionPane.WARNING_MESSAGE);
            if (confirm == JOptionPane.YES_OPTION) {
                boolean ok = dao.eliminar(local.getId());
                if (ok) {
                    JOptionPane.showMessageDialog(this,
                        "Local eliminado correctamente.",
                        "Eliminado", JOptionPane.INFORMATION_MESSAGE);
                    cargarLocales("", ""); // refrescar tabla
                }
                // Si no se pudo, el DAO ya mostró el mensaje de error
            }
        });
    }

    /**
     * Carga los locales en la tabla aplicando los filtros indicados.
     * Si los filtros están vacíos muestra todos los locales.
     * Llamado al abrir la ventana y después de cada cambio.
     */
    public void cargarLocales(String nombre, String direccion) {
        locales = dao.buscarConFiltros(nombre, direccion);
        modelo.setRowCount(0); // limpiar tabla
        for (Local l : locales) {
            modelo.addRow(new Object[]{
                l.getId(),           // columna 0 — OCULTA
                l.getNombre(),       // columna 1
                l.getDireccion(),    // columna 2
                l.getTelefono() != null ? l.getTelefono() : "—", // columna 3
                l.getCapacidad()     // columna 4
            });
        }
    }
}