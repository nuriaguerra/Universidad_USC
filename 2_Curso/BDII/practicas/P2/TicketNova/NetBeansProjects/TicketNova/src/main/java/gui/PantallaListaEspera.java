package gui;

import dao.EntradaDAO;
import model.Edicion;
import model.Entrada;

import javax.swing.*;
import java.awt.*;
import java.sql.Date;
import java.sql.SQLException;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * Pantalla de lista de espera (Transacción T15).
 * Registra al cliente en la cola y actualiza su posición periódicamente.
 * Cuando ocupa la posición 1, habilita el acceso al pago.
 */
public class PantallaListaEspera extends JFrame {

    private final EntradaDAO dao = new EntradaDAO();
    private final String  nifCliente;
    private final Edicion edicion;
    private final Entrada tipoEntrada;
    private final int     cantidad;

    private JLabel lblPosicion;
    private JButton btnPagar;
    private ScheduledExecutorService scheduler;

    public PantallaListaEspera(String nifCliente, Edicion edicion,
                                Entrada tipoEntrada, int cantidad) {
        this.nifCliente  = nifCliente;
        this.edicion     = edicion;
        this.tipoEntrada = tipoEntrada;
        this.cantidad    = cantidad;
        initUI();
        inscribirse();
    }

    private void initUI() {
        setTitle("Lista de espera – TicketNova");
        setDefaultCloseOperation(JFrame.DO_NOTHING_ON_CLOSE);
        setSize(380, 240);
        setLocationRelativeTo(null);
        setResizable(false);

        JPanel panel = new JPanel(new GridBagLayout());
        panel.setBackground(Color.WHITE);
        panel.setBorder(BorderFactory.createEmptyBorder(20, 30, 20, 30));
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(10, 5, 10, 5);
        g.fill   = GridBagConstraints.HORIZONTAL;

        JLabel lblTitulo = new JLabel("¡Estás en la lista de espera!", SwingConstants.CENTER);
        lblTitulo.setFont(new Font("SansSerif", Font.BOLD, 15));
        lblTitulo.setForeground(new Color(20, 50, 120));
        g.gridx = 0; g.gridy = 0; g.gridwidth = 2;
        panel.add(lblTitulo, g);

        lblPosicion = new JLabel("Estás en la posición: calculando…", SwingConstants.CENTER);
        lblPosicion.setFont(new Font("SansSerif", Font.PLAIN, 13));
        g.gridy = 1;
        panel.add(lblPosicion, g);

        JLabel lblInfo = new JLabel("Tu posición se actualiza automáticamente.", SwingConstants.CENTER);
        lblInfo.setFont(new Font("SansSerif", Font.ITALIC, 11));
        lblInfo.setForeground(Color.GRAY);
        g.gridy = 2;
        panel.add(lblInfo, g);

        // Botones
        JButton btnSalir = new JButton("Salir");
        btnPagar = new JButton("Proceder al pago");
        btnPagar.setBackground(new Color(30, 90, 180));
        btnPagar.setForeground(Color.WHITE);
        btnPagar.setFocusPainted(false);
        btnPagar.setEnabled(false);

        JPanel pnlBtns = new JPanel(new FlowLayout(FlowLayout.CENTER, 12, 0));
        pnlBtns.setBackground(Color.WHITE);
        pnlBtns.add(btnSalir);
        pnlBtns.add(btnPagar);
        g.gridy = 3;
        panel.add(pnlBtns, g);

        add(panel);

        btnSalir.addActionListener(e -> cancelarYSalir());

        btnPagar.addActionListener(e -> {
            detenerActualizacion();
            new PantallaPago(nifCliente, edicion, tipoEntrada, cantidad, this).setVisible(true);
            setVisible(false);
        });

        // Cerrar ventana = salir de la cola
        addWindowListener(new java.awt.event.WindowAdapter() {
            @Override
            public void windowClosing(java.awt.event.WindowEvent e) {
                cancelarYSalir();
            }
        });
    }

    private void inscribirse() {
        Date fecha = new Date(edicion.getFecha().getTime());
        try {
            int pos = dao.inscribirseEnListaEspera(edicion.getIdEvento(), fecha, nifCliente);
            actualizarEtiquetaPosicion(pos);
        } catch (SQLException ex) {
            JOptionPane.showMessageDialog(this,
                "Error al inscribirse: " + ex.getMessage(),
                "Error", JOptionPane.ERROR_MESSAGE);
        }

        // Actualizar posición cada 5 segundos
        scheduler = Executors.newSingleThreadScheduledExecutor();
        scheduler.scheduleAtFixedRate(() -> {
            try {
                int pos = dao.consultarPosicionEnCola(edicion.getIdEvento(), fecha, nifCliente);
                SwingUtilities.invokeLater(() -> {
                    actualizarEtiquetaPosicion(pos);
                    if (pos <= 1) {
                        btnPagar.setEnabled(true);
                        lblPosicion.setText("¡Es tu turno! Puedes proceder al pago.");
                        lblPosicion.setForeground(new Color(0, 140, 0));
                    }
                });
            } catch (SQLException ignored) {}
        }, 5, 5, TimeUnit.SECONDS);
    }

    private void actualizarEtiquetaPosicion(int pos) {
        if (pos > 1) {
            lblPosicion.setText("Estás en la posición: " + pos);
            lblPosicion.setForeground(Color.DARK_GRAY);
        }
    }

    private void cancelarYSalir() {
        detenerActualizacion();
        try {
            Date fecha = new Date(edicion.getFecha().getTime());
            dao.salirDeListaEspera(edicion.getIdEvento(), fecha, nifCliente);
        } catch (SQLException ignored) {}
        dispose();
    }

    public void detenerActualizacion() {
        if (scheduler != null && !scheduler.isShutdown()) {
            scheduler.shutdownNow();
        }
    }
}
