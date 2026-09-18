/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gui;

import baseDatos.*;
import aplicacion.*;

import javax.swing.*;
import java.awt.*;

/**
 *
 * @author alumnogreibd
 */

/**
 * Ventana de gestión de un local (T3 — Alta y modificación).
 * Si local == null → modo CREAR (botón "CREAR").
 * Si local != null → modo EDITAR (botón "GUARDAR").
 *
 * El campo ID es siempre no editable porque lo genera la BD.
 * Al crear, se muestra el ID asignado por la BD después de insertar.
 */
public class PantallaGestionLocal extends JFrame {

    private final DAOLocal dao;
    private final PantallaBusquedaLocales pantallaPadre; // para refrescar la tabla
    private Local localActual; // null si modo crear, objeto si modo editar

    private JTextField txtId;        // no editable — lo asigna la BD
    private JTextField txtNombre;
    private JTextField txtDireccion;
    private JTextField txtTelefono;
    private JTextField txtCapacidad;
    private JButton    btnAccion;    // cambia entre "CREAR" y "GUARDAR"

    public PantallaGestionLocal(Local local, DAOLocal dao,
                                 PantallaBusquedaLocales pantallaPadre) {
        this.localActual   = local;
        this.dao           = dao;
        this.pantallaPadre = pantallaPadre;
        initUI();
        rellenarCampos(); // rellena si es modo editar, deja en blanco si es crear
    }

    private void initUI() {
        boolean modoEdicion = (localActual != null);

        setTitle(modoEdicion ? "Editar local – TicketNova" : "Añadir local – TicketNova");
        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(380, 310);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(15, 20, 15, 20));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(5, 5, 5, 5);
        g.fill = GridBagConstraints.HORIZONTAL;

        // Título de la ventana
        JLabel lblTitulo = new JLabel(modoEdicion ? "Editar local:" : "Añadir local:");
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 14));
        lblTitulo.setForeground(new Color(20, 50, 120));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(lblTitulo, g);
        g.gridwidth = 1;

        // Campos del formulario
        txtNombre    = new JTextField(18);
        txtDireccion = new JTextField(18);
        txtTelefono  = new JTextField(12);
        txtCapacidad = new JTextField(8);
        txtId        = new JTextField(8);

        // El ID nunca es editable — lo genera la BD automáticamente
        txtId.setEditable(false);
        txtId.setBackground(new Color(220, 220, 220));
        txtId.setToolTipText("El ID es generado automáticamente por la base de datos");

        int fila = 1;
        fila = addCampo(panel, g, fila, "Nombre:",    txtNombre);
        fila = addCampo(panel, g, fila, "Dirección:", txtDireccion);
        fila = addCampo(panel, g, fila, "Teléfono:",  txtTelefono);
        fila = addCampo(panel, g, fila, "Aforo:",     txtCapacidad);
        fila = addCampo(panel, g, fila, "ID:",        txtId);

        // Botón de acción (CREAR o GUARDAR según el modo)
        btnAccion = new JButton(modoEdicion ? "GUARDAR" : "CREAR");
        btnAccion.setBackground(new Color(30, 90, 180));
        btnAccion.setForeground(Color.WHITE);
        btnAccion.setFocusPainted(false);
        btnAccion.setFont(new Font("SansSerif", Font.BOLD, 13));

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnAccion);
        g.gridx = 0; g.gridy = fila; g.gridwidth = 2;
        panel.add(pnlBtns, g);

        add(panel);

        // Acción del botón principal
        btnAccion.addActionListener(e -> {
            if (localActual == null) {
                crearLocal();
            } else {
                guardarCambios();
            }
        });
    }

    /**
     * Rellena los campos con los datos del local si estamos en modo edición.
     * En modo creación los campos quedan en blanco.
     */
    private void rellenarCampos() {
        if (localActual != null) {
            txtId.setText(String.valueOf(localActual.getId()));
            txtNombre.setText(localActual.getNombre());
            txtDireccion.setText(localActual.getDireccion());
            txtTelefono.setText(localActual.getTelefono() != null
                                ? localActual.getTelefono() : "");
            txtCapacidad.setText(String.valueOf(localActual.getCapacidad()));
        }
    }

    /**
     * Valida los campos comunes a crear y editar.
     * Devuelve null si hay error, o el Local construido si todo está bien.
     */
    private Local validarCampos() {
        String nombre     = txtNombre.getText().trim();
        String direccion  = txtDireccion.getText().trim();
        String telefono   = txtTelefono.getText().trim();
        String capacidadStr = txtCapacidad.getText().trim();

        // Validaciones básicas antes de tocar la BD
        if (nombre.isEmpty()) {
            JOptionPane.showMessageDialog(this,
                "El nombre del local es obligatorio.",
                "Campo requerido", JOptionPane.WARNING_MESSAGE);
            txtNombre.requestFocus();
            return null;
        }
        if (direccion.isEmpty()) {
            JOptionPane.showMessageDialog(this,
                "La dirección del local es obligatoria.",
                "Campo requerido", JOptionPane.WARNING_MESSAGE);
            txtDireccion.requestFocus();
            return null;
        }
        if (capacidadStr.isEmpty()) {
            JOptionPane.showMessageDialog(this,
                "El aforo es obligatorio.",
                "Campo requerido", JOptionPane.WARNING_MESSAGE);
            txtCapacidad.requestFocus();
            return null;
        }

        int capacidad;
        try {
            capacidad = Integer.parseInt(capacidadStr);
            if (capacidad <= 0) throw new NumberFormatException();
        } catch (NumberFormatException ex) {
            JOptionPane.showMessageDialog(this,
                "El aforo debe ser un número entero mayor que cero.",
                "Formato incorrecto", JOptionPane.ERROR_MESSAGE);
            txtCapacidad.requestFocus();
            return null;
        }

        // Crear objeto Local con los datos validados
        Local local = new Local();
        local.setNombre(nombre);
        local.setDireccion(direccion);
        local.setTelefono(telefono.isEmpty() ? null : telefono);
        local.setCapacidad(capacidad);
        return local;
    }

    /**
     * Modo CREAR: inserta un nuevo local en la BD.
     * Después de insertar muestra el ID generado por la BD.
     */
    private void crearLocal() {
        Local local = validarCampos();
        if (local == null) return; // validación falló

        Local insertado = dao.insertar(local);
        if (insertado != null) {
            // Mostrar el ID que generó la BD en el campo
            txtId.setText(String.valueOf(insertado.getId()));
            JOptionPane.showMessageDialog(this,
                "Local creado correctamente con ID: " + insertado.getId(),
                "Éxito", JOptionPane.INFORMATION_MESSAGE);
            
            // Refrescar la tabla de la pantalla padre
            if (pantallaPadre != null) pantallaPadre.cargarLocales("", "");
            dispose(); // cerrar esta ventana
        }
        // Si insertado es null, el DAO ya mostró el error
    }

    /**
     * Modo EDITAR: actualiza los datos del local existente en la BD.
     */
    private void guardarCambios() {
        Local local = validarCampos();
        if (local == null) return;

        // Preservamos el ID del local que estamos editando
        local.setId(localActual.getId());

        dao.actualizar(local);
        JOptionPane.showMessageDialog(this,
            "Local actualizado correctamente.",
            "Éxito", JOptionPane.INFORMATION_MESSAGE);
        // Actualizar el objeto en memoria para que la ventana de búsqueda lo refleje
        localActual.setNombre(local.getNombre());
        localActual.setDireccion(local.getDireccion());
        localActual.setTelefono(local.getTelefono());
        localActual.setCapacidad(local.getCapacidad());
        // Refrescar la tabla de la pantalla padre
        if (pantallaPadre != null) pantallaPadre.cargarLocales("", "");
        dispose();
    }

    /**
     * Método auxiliar: añade una fila etiqueta + campo al panel GridBag.
     * Devuelve el número de fila siguiente para seguir añadiendo.
     */
    private int addCampo(JPanel p, GridBagConstraints g,
                          int fila, String etiqueta, JComponent campo) {
        g.gridx = 0; g.gridy = fila; g.gridwidth = 1;
        JLabel lbl = new JLabel(etiqueta);
        lbl.setFont(new Font("SansSerif", Font.BOLD, 12));
        p.add(lbl, g);
        g.gridx = 1;
        p.add(campo, g);
        return fila + 1;
    }
}