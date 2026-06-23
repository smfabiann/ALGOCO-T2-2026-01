import os
import pandas as pd
import matplotlib.pyplot as plt

def main():
    # Rutas basadas en la ubicación del script para que funcione desde cualquier directorio
    script_dir = os.path.dirname(os.path.abspath(__file__))
    csv_path = os.path.abspath(os.path.join(script_dir, "..", "data", "measurements", "measurements.csv"))
    plot_dir = os.path.abspath(os.path.join(script_dir, "..", "data", "plots"))

    if not os.path.exists(plot_dir):
        os.makedirs(plot_dir)

    try:
        df = pd.read_csv(csv_path)
    except FileNotFoundError:
        print(f"Error: No se encontró el archivo {csv_path}")
        return

    algorithms = df['algorithm'].unique()

    # Calculamos también los promedios para dibujar la línea de tendencia sobre el scatter
    numeric_cols = ['n', 'time_ms', 'memory_kb', 'satisfaction']
    grouped = df.groupby(['algorithm', 'n'])[numeric_cols[1:]].mean().reset_index()

    # Usamos un ciclo de colores para que scatter y plot compartan color por algoritmo
    prop_cycle = plt.rcParams['axes.prop_cycle']
    colors = prop_cycle.by_key()['color']

    # 1. Gráfico de Tiempo vs Tamaño de entrada
    plt.figure(figsize=(10, 6))
    for idx, algo in enumerate(algorithms):
        color = colors[idx % len(colors)]
        subset = df[df['algorithm'] == algo]
        subset_mean = grouped[grouped['algorithm'] == algo]
        
        # Puntos de dispersión
        plt.scatter(subset['n'], subset['time_ms'], alpha=0.3, color=color)
        # Línea de tendencia (promedio)
        plt.plot(subset_mean['n'], subset_mean['time_ms'], marker='o', label=algo, color=color)
        
    plt.title('Tamaño de Entrada (N) vs Tiempo de Ejecución')
    plt.xlabel('Tamaño de Entrada (N)')
    plt.ylabel('Tiempo (ms) - Escala Logarítmica')
    plt.yscale('log')
    plt.legend()
    plt.grid(True, which="both", ls="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(plot_dir, 'time_vs_n.png'))
    plt.close()

    # 2. Gráfico de Memoria vs Tamaño de entrada
    plt.figure(figsize=(10, 6))
    for idx, algo in enumerate(algorithms):
        color = colors[idx % len(colors)]
        subset = df[df['algorithm'] == algo]
        subset_mean = grouped[grouped['algorithm'] == algo]
        
        # Puntos de dispersión
        plt.scatter(subset['n'], subset['memory_kb'], alpha=0.3, color=color)
        # Línea de tendencia (promedio)
        plt.plot(subset_mean['n'], subset_mean['memory_kb'], marker='o', label=algo, color=color)
        
    plt.title('Tamaño de Entrada (N) vs Espacio Utilizado')
    plt.xlabel('Tamaño de Entrada (N)')
    plt.ylabel('Memoria (KB) - Escala Logarítmica')
    plt.yscale('log')
    plt.legend()
    plt.grid(True, which="both", ls="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(plot_dir, 'memory_vs_n.png'))
    plt.close()

    # 3. Gráfico de Rendimiento (Satisfacción vs Tamaño de entrada)
    plt.figure(figsize=(10, 6))
    for idx, algo in enumerate(algorithms):
        color = colors[idx % len(colors)]
        subset = df[df['algorithm'] == algo]
        subset_mean = grouped[grouped['algorithm'] == algo]
        
        # Puntos de dispersión
        plt.scatter(subset['n'], subset['satisfaction'], alpha=0.3, color=color)
        # Línea de tendencia (promedio)
        plt.plot(subset_mean['n'], subset_mean['satisfaction'], marker='o', label=algo, color=color)
        
    plt.title('Rendimiento: Tamaño de Entrada (N) vs Satisfacción Obtenida')
    plt.xlabel('Tamaño de Entrada (N)')
    plt.ylabel('Satisfacción')
    plt.legend()
    plt.grid(True, ls="--", alpha=0.7)
    plt.tight_layout()
    plt.savefig(os.path.join(plot_dir, 'satisfaction_vs_n.png'))
    plt.close()

    print(f"Gráficos de dispersión generados exitosamente en la carpeta {plot_dir}")

if __name__ == '__main__':
    main()
