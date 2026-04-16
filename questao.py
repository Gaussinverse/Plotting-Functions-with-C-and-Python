import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
import numpy as np

# Listas para armazenar os dados
x_vals = []
y_vals = []
z_vals = []

try:
  # O 'r' antes das aspas é importante no windows,para nao confundir as barras invertidas, lembrando que tem que referenciar o local, porque o python é cego , não consegue enxergar quem estar na output sem o caminho
    with open(r'C:\Users\Pedro Arthur\Desktop\Trabalho de Sandro\questao2\output\arq_destino.txt', 'r') as f:    
        for line in f:
            # Lê cada linha e separa os valores
            parts = line.split()
            if len(parts) == 3:
                x_vals.append(float(parts[0]))
                y_vals.append(float(parts[1]))
                z_vals.append(float(parts[2]))
except FileNotFoundError:
    print("Erro: O arquivo 'arq_destino.txt' não foi encontrado. Rode o C++ primeiro.")
    exit()

X = np.array(x_vals)
Y = np.array(y_vals)
Z = np.array(z_vals)

#  Configurar o grafico 3D
fig = plt.figure(figsize=(10, 7))
ax = fig.add_subplot(111, projection='3d')


# Se for uma malha densa, podemos usar plot_trisurf para criar a superfície
surf = ax.plot_trisurf(X, Y, Z, cmap='viridis', edgecolor='none')


fig.colorbar(surf, ax=ax, shrink=0.5, aspect=5)


ax.set_title(r'$f(x, y) = x^2 + y^2 - \cos(18x) - \cos(18y)$')
ax.set_xlabel('x')
ax.set_ylabel('y')
ax.set_zlabel('f(x, y)')

plt.show()