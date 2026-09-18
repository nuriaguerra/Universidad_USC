"""
graficas_practica2.py
=====================
Script para generar todas las gráficas de la Práctica 2 de Arquitectura
de Computadores (Método de Jacobi).

Requisitos:
    pip install matplotlib numpy

Uso:
    python3 graficas_practica2.py

Las imágenes se guardan en el mismo directorio con nombres:
    grafica1_ciclos_lineas.png
    grafica2_speedup_lineas.png
    grafica3_simd_speedup.png
    grafica4_v2opts_barras_n1250.png
    grafica4_v2opts_barras_n2000.png
    grafica4_v2opts_barras_n3200.png
    grafica5_versiones_barras_n1250.png
    grafica5_versiones_barras_n2000.png
    grafica5_versiones_barras_n3200.png
"""

import numpy as np
import matplotlib
matplotlib.use('Agg')          # backend sin pantalla; cambia a 'TkAgg' si quieres ventana
import matplotlib.pyplot as plt

# ══════════════════════════════════════════════════════════════════════════════
# DATOS  —  10 medidas por versión y tamaño (ciclos de reloj)
# ══════════════════════════════════════════════════════════════════════════════

# v1: versión secuencial base
v1 = {
    1250: [58779581840, 58790334012, 58690208990, 58894180802, 58821512506,
           58803354810, 58755814426, 58726261340, 58844125214, 59001854796],
    2000: [223235681508, 222599379590, 222449907232, 222782484180, 222570359828,
           222560044278, 223185649064, 223141922124, 223077754820, 222729278280],
    3200: [900092482512, 895754969464, 894929036578, 902627422844, 911945095492,
           915918534722, 903938502938, 902394013608, 903461972644, 898146720648],
}

# v2: optimizaciones de caché (combinación final)
v2 = {
    1250: [60772941276, 61377029114, 61353661156, 61220860330, 61344662510,
           61275607914, 61357696484, 61349864232, 61279351142, 61308348612],
    2000: [232551909974, 225825166778, 221156860596, 221207155236, 221304251106,
           221258081278, 221318841000, 221329068414, 221316645760, 221253473076],
    3200: [894161515994, 897233173922, 894016810370, 892062413688, 891864476310,
           891595474160, 892425417032, 894605177002, 894758402548, 895007943534],
}

# v3: OpenMP con 1 hilo
v3 = {
    1250: [61267436730, 61844637774, 61804677782, 61683349828, 61662510176,
           61766479674, 61805962770, 61864867378, 61942654650, 61793466886],
    2000: [233663415914, 226862052950, 222023497572, 222280289934, 223099664420,
           222367673692, 222352247006, 222649504930, 222150132274, 222213079958],
    3200: [897326870740, 897490059470, 897207773780, 896373969610, 894663278394,
           895053023416, 895590403542, 897699183370, 898472123468, 897491943472],
}

# v4: SIMD AVX2 + FMA
v4 = {
    1250: [30054038018, 31057176918, 31367551962, 31645423124, 31440417932,
           31285158576, 31339002558, 31161538554, 31301636926, 31276312112],
    2000: [117209229636, 118382818766, 117518516252, 117706092990, 117845899116,
           109439722132, 106343545814, 106325787816, 106205763718, 106399660430],
    3200: [430443601676, 434252738116, 431293258028, 431076390496, 430469845120,
           434997356152, 430992568214, 430400063964, 430036106078, 430285111650],
}

# Optimizaciones individuales de v2 (compiladas con -O0, 3 medidas cada una)
v2_1 = {   # eliminación del if (división de lazos)
    1250: [57596084956, 57339082604, 57384464248],
    2000: [220973454756, 219934239942, 219838738836],
    3200: [889186867856, 891289439770, 888312416178],
}
v2_2 = {   # fusión de lazos (norm2 + copia en un solo bucle)
    1250: [57543456900, 57477153868, 57548653458],
    2000: [220534903806, 220611660574, 220816307892],
    3200: [892182816122, 892180918388, 891460212600],
}
v2_3 = {   # desenrollado ×4
    1250: [57334945222, 57389355780, 57548508788],
    2000: [219655501516, 219746184354, 219694493546],
    3200: [888957457286, 888566959280, 887313064058],
}
v2_4 = {   # tiling / blocking (BLOQUE=64)
    1250: [57507947272, 57569407802, 57955983604],
    2000: [221409621200, 221223071992, 220465756870],
    3200: [893542319056, 892626618626, 896064585032],
}

# ══════════════════════════════════════════════════════════════════════════════
# CONSTANTES DE ESTILO
# ══════════════════════════════════════════════════════════════════════════════

ns = [1250, 2000, 3200]

# Colores por versión
colors = {
    'v1': '#2196F3',   # azul
    'v2': '#FF9800',   # naranja
    'v3': '#4CAF50',   # verde
    'v4': '#E91E63',   # rosa/rojo
}

# Marcadores por versión
markers = {
    'v1': 'o',
    'v2': 's',
    'v3': '^',
    'v4': 'D',
}

# Etiquetas legibles
labels = {
    'v1': 'v1 (base)',
    'v2': 'v2 (caché)',
    'v3': 'v3 (OpenMP 1h.)',
    'v4': 'v4 (SIMD AVX2)',
}

# Colores de las 4 optimizaciones individuales
opt_colors = ['#1976D2', '#388E3C', '#F57C00', '#7B1FA2']

# Etiquetas de las 4 optimizaciones individuales (multilínea para que quepan)
opt_labels = [
    'v2_1\n(sin if)',
    'v2_2\n(fusión\nlazos)',
    'v2_3\n(desenr.\n×4)',
    'v2_4\n(tiling\n64)',
]


def med(lst):
    """Devuelve la mediana de una lista de valores."""
    return np.median(lst)


# ══════════════════════════════════════════════════════════════════════════════
# GRÁFICA 1 — Ciclos totales (líneas)
# ══════════════════════════════════════════════════════════════════════════════

def grafica1_ciclos_lineas():
    fig, ax = plt.subplots(figsize=(8, 5))

    for ver, data in [('v1', v1), ('v2', v2), ('v3', v3), ('v4', v4)]:
        meds = [med(data[n]) / 1e9 for n in ns]
        ax.plot(ns, meds,
                marker=markers[ver],
                color=colors[ver],
                linewidth=2.2,
                markersize=8,
                label=labels[ver])
        # Anotar valor sobre/bajo cada punto
        for n, m in zip(ns, meds):
            offset = -16 if ver == 'v2' else 10
            ax.annotate(f'{m:.1f}',
                        (n, m),
                        textcoords="offset points",
                        xytext=(0, offset),
                        ha='center',
                        fontsize=8.5,
                        color=colors[ver],
                        fontweight='bold')

    ax.set_xlabel('Tamaño del problema n', fontsize=12)
    ax.set_ylabel('Ciclos (×10⁹)', fontsize=12)
    ax.set_title('Ciclos de ejecución por versión\n(mediana de 10 medidas, −O2)',
                 fontsize=13, fontweight='bold')
    ax.set_xticks(ns)
    ax.legend(fontsize=10, loc='upper left')
    ax.grid(True, alpha=0.3)
    ax.set_ylim(0, 1100)

    fig.tight_layout()
    fig.savefig('grafica1_ciclos_lineas.png', dpi=160, bbox_inches='tight')
    plt.close()
    print("✓  grafica1_ciclos_lineas.png")


# ══════════════════════════════════════════════════════════════════════════════
# GRÁFICA 2 — Speedup v2, v3, v4 vs v1 (líneas)
# ══════════════════════════════════════════════════════════════════════════════

def grafica2_speedup_lineas():
    fig, ax = plt.subplots(figsize=(8, 5))

    ax.axhline(1.0, color='gray', linestyle='--', linewidth=1.5,
               label='Referencia v1 (1.0×)', alpha=0.7)

    for ver, data in [('v2', v2), ('v3', v3), ('v4', v4)]:
        speeds = [med(v1[n]) / med(data[n]) for n in ns]
        ax.plot(ns, speeds,
                marker=markers[ver],
                color=colors[ver],
                linewidth=2.4,
                markersize=9,
                label=labels[ver])
        for n, s in zip(ns, speeds):
            offset = 12 if ver == 'v4' else -16
            ax.annotate(f'{s:.3f}×',
                        (n, s),
                        textcoords="offset points",
                        xytext=(0, offset),
                        ha='center',
                        fontsize=9,
                        color=colors[ver],
                        fontweight='bold')

    ax.set_xlabel('Tamaño del problema n', fontsize=12)
    ax.set_ylabel('Speedup respecto a v1 (−O2)', fontsize=12)
    ax.set_title('Speedup de v2, v3 y v4 frente a v1', fontsize=13, fontweight='bold')
    ax.set_xticks(ns)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)
    ax.set_ylim(0.85, 2.5)

    fig.tight_layout()
    fig.savefig('grafica2_speedup_lineas.png', dpi=160, bbox_inches='tight')
    plt.close()
    print("✓  grafica2_speedup_lineas.png")


# ══════════════════════════════════════════════════════════════════════════════
# GRÁFICA 3 — Speedup SIMD destacado con límite teórico (líneas)
# ══════════════════════════════════════════════════════════════════════════════

def grafica3_simd_speedup():
    fig, ax = plt.subplots(figsize=(8, 5))

    speed_v4 = [med(v1[n]) / med(v4[n]) for n in ns]
    speed_v2 = [med(v1[n]) / med(v2[n]) for n in ns]
    speed_v3 = [med(v1[n]) / med(v3[n]) for n in ns]

    # Línea teórica AVX2
    ax.axhline(4.0, color='#E91E63', linestyle=':', linewidth=1.5,
               alpha=0.5, label='Límite teórico AVX2 (4×)')
    # Línea de referencia
    ax.axhline(1.0, color='gray', linestyle='--', linewidth=1.2, alpha=0.6)

    ax.plot(ns, speed_v4, marker='D', color='#E91E63',
            linewidth=2.8, markersize=10, label='v4 (SIMD AVX2)', zorder=5)
    ax.plot(ns, speed_v2, marker='s', color='#FF9800',
            linewidth=1.8, markersize=7, label='v2 (caché)', zorder=3, alpha=0.85)
    ax.plot(ns, speed_v3, marker='^', color='#4CAF50',
            linewidth=1.8, markersize=7, label='v3 (OpenMP 1h.)', zorder=3, alpha=0.85)

    for n, s in zip(ns, speed_v4):
        ax.annotate(f'{s:.2f}×', (n, s),
                    textcoords="offset points", xytext=(8, 8),
                    fontsize=10, color='#E91E63', fontweight='bold')

    ax.set_xlabel('Tamaño del problema n', fontsize=12)
    ax.set_ylabel('Speedup vs v1 (−O2)', fontsize=12)
    ax.set_title('Speedup SIMD AVX2 vs versiones escalares', fontsize=13, fontweight='bold')
    ax.set_xticks(ns)
    ax.set_ylim(0.6, 4.8)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    fig.tight_layout()
    fig.savefig('grafica3_simd_speedup.png', dpi=160, bbox_inches='tight')
    plt.close()
    print("✓  grafica3_simd_speedup.png")


# ══════════════════════════════════════════════════════════════════════════════
# GRÁFICA 4 — Barras speedup optimizaciones individuales v2 (una por n)
# ══════════════════════════════════════════════════════════════════════════════

def grafica4_v2opts_barras():
    for n_val in [1250, 2000, 3200]:
        fig, ax = plt.subplots(figsize=(7, 5))

        speeds = [
            med(v1[n_val]) / med(v2_1[n_val]),
            med(v1[n_val]) / med(v2_2[n_val]),
            med(v1[n_val]) / med(v2_3[n_val]),
            med(v1[n_val]) / med(v2_4[n_val]),
        ]

        bars = ax.bar(opt_labels, speeds,
                      color=opt_colors,
                      width=0.5,
                      edgecolor='white',
                      linewidth=1.2)

        ax.axhline(1.0, color='gray', linestyle='--', linewidth=1.5,
                   label='Referencia v1 (1.0×)')

        # Etiqueta encima de cada barra
        for bar, s in zip(bars, speeds):
            ax.text(bar.get_x() + bar.get_width() / 2,
                    bar.get_height() + 0.0008,
                    f'{s:.4f}×',
                    ha='center', va='bottom',
                    fontsize=11, fontweight='bold', color='black')

        ax.set_ylabel('Speedup vs v1 (−O0)', fontsize=12)
        ax.set_title(f'Speedup optimizaciones individuales v2 — n={n_val}',
                     fontsize=13, fontweight='bold')

        # Ajustar escala Y para que las diferencias sean visibles
        ymin = min(speeds) - 0.005
        ymax = max(speeds) + 0.010
        ax.set_ylim(ymin, ymax)

        ax.legend(fontsize=10)
        ax.grid(axis='y', alpha=0.3)
        ax.tick_params(axis='x', labelsize=11)

        fig.tight_layout()
        fname = f'grafica4_v2opts_barras_n{n_val}.png'
        fig.savefig(fname, dpi=160, bbox_inches='tight')
        plt.close()
        print(f"✓  {fname}")


# ══════════════════════════════════════════════════════════════════════════════
# GRÁFICA 5 — Barras comparativa ciclos de todas las versiones (una por n)
# ══════════════════════════════════════════════════════════════════════════════

def grafica5_versiones_barras():
    vers_keys   = ['v1',     'v2',     'v3',          'v4']
    vers_labels_bar = ['v1\n(base)', 'v2\n(caché)', 'v3\n(OpenMP\n1h.)', 'v4\n(SIMD\nAVX2)']
    bar_colors  = [colors[v] for v in vers_keys]
    all_data    = {'v1': v1, 'v2': v2, 'v3': v3, 'v4': v4}

    for n_val in [1250, 2000, 3200]:
        fig, ax = plt.subplots(figsize=(7, 5))

        meds_ciclos = [med(all_data[v][n_val]) / 1e9 for v in vers_keys]

        bars = ax.bar(vers_labels_bar, meds_ciclos,
                      color=bar_colors,
                      width=0.5,
                      edgecolor='white',
                      linewidth=1.2)

        # Etiqueta encima de cada barra
        for bar, c in zip(bars, meds_ciclos):
            ax.text(bar.get_x() + bar.get_width() / 2,
                    bar.get_height() + 0.5,
                    f'{c:.1f}',
                    ha='center', va='bottom',
                    fontsize=11, fontweight='bold')

        ax.set_ylabel('Ciclos medianos (×10⁹)', fontsize=12)
        ax.set_title(f'Comparativa de ciclos por versión — n={n_val}',
                     fontsize=13, fontweight='bold')
        ax.grid(axis='y', alpha=0.3)
        ax.tick_params(axis='x', labelsize=11)

        fig.tight_layout()
        fname = f'grafica5_versiones_barras_n{n_val}.png'
        fig.savefig(fname, dpi=160, bbox_inches='tight')
        plt.close()
        print(f"✓  {fname}")


# ══════════════════════════════════════════════════════════════════════════════
# MAIN
# ══════════════════════════════════════════════════════════════════════════════

if __name__ == '__main__':
    print("Generando gráficas...\n")
    grafica1_ciclos_lineas()
    grafica2_speedup_lineas()
    grafica3_simd_speedup()
    grafica4_v2opts_barras()
    grafica5_versiones_barras()
    print("\nListo. Se han generado 9 archivos PNG.")
