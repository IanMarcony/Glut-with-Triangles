import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

FILE_NAME = 'benchmark_data.csv'

def interpolate_crossing_point(df, threshold):
   
    df_sorted = df.sort_values('Triangulos').reset_index(drop=True)

    for i in range(1, len(df_sorted)):
        y1 = df_sorted.loc[i-1, 'FPS']
        y2 = df_sorted.loc[i, 'FPS']
        
        if y1 > threshold and y2 <= threshold:
            x1 = df_sorted.loc[i-1, 'Triangulos']
            x2 = df_sorted.loc[i, 'Triangulos']

            if y2 == y1:
                return x1, threshold 

            x_cross = x1 + (x2 - x1) * (threshold - y1) / (y2 - y1)
            
            return x_cross, threshold

    return None, None 

if not os.path.exists(FILE_NAME):
    print(f"Erro: Arquivo '{FILE_NAME}' não encontrado.")
    print("Execute o programa C++ e pressione 'B' para gerar o arquivo de dados.")
else:
    try:
        df = pd.read_csv(FILE_NAME)
        
        
        plt.figure(figsize=(10, 6))
        
        
        plt.plot(df['Triangulos'], df['FPS'], marker='o', linestyle='-', color='b')
        
        
        thresholds = [50, 30, 20, 15]
        
        for threshold in thresholds:
            
            plt.axhline(y=threshold, color='r', linestyle='--', label=f'Limite {threshold} FPS')
            
            
            x_cross, y_cross = interpolate_crossing_point(df, threshold)
            
            if x_cross is not None:
                
                plt.plot(x_cross, y_cross, marker='x', markersize=8, color='k', label='Ponto de Cruzamento', linestyle='')
                
                
                annotation_text = f"{int(round(x_cross)):,}".replace(",", ".") + " triângulos"
                
                
                plt.annotate(
                    annotation_text, 
                    xy=(x_cross, y_cross), 
                    xytext=(5, -15), 
                    textcoords='offset points', 
                    fontsize=9,
                    arrowprops=dict(arrowstyle="-", connectionstyle="arc3,rad=0.2", color='black', lw=0.5)
                )

        
        plt.title('Performance de Renderização: FPS vs. Quantidade de Triângulos')
        plt.xlabel('Quantidade de Triângulos')
        plt.ylabel('FPS (Frames Per Second)')
        plt.grid(True, which='both', linestyle='--', linewidth=0.5)
        
        
        handles, labels = plt.gca().get_legend_handles_labels()
        unique_labels = dict(zip(labels, handles))
        plt.legend(unique_labels.values(), unique_labels.keys(), loc='upper right')


        if df['Triangulos'].max() > 10000:
            plt.xscale('log')
        
        plt.tight_layout()
        plt.show()
        
    except Exception as e:
        print(f"Erro ao processar ou plotar os dados: {e}")