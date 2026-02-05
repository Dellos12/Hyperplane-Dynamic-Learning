# %%
import numpy as np
np.bool = np.bool_
np.float = float  # O MXNet costuma pedir este também
np.int = int      # E este para evitar o próximo erro

import mxnet as mx
from mxnet import nd

# %%

class HyperplaneEngine:
    def __init__(self, dim=132, damping=0.98, tension=0.015, diffusion=0.3):
        self.dim = dim
        self.ctx = mx.cpu()
        
        # Estado (Posição), Velocidade (Reverbe) e Âncora (Determinismo)
        self.field = nd.full(shape=(1, 1, dim, dim), val=0.5, ctx=self.ctx)
        self.velocity = nd.zeros(shape=(1, 1, dim, dim), ctx=self.ctx)
        self.anchor = nd.full(shape=(1, 1, dim, dim), val=0.5, ctx=self.ctx)
        
        # Parâmetros Físicos
        self.damping = damping     # Persistência temporal
        self.tension = tension     # Puxão para a base estável
        self.diffusion = diffusion # Força da onda entre vizinhos

    def inject_signal(self, x, y, impulse, radius=3):
        """Injeta uma massa de energia (rajada) no campo fluido"""
        v_np = self.velocity.asnumpy()
        for i in range(-radius, radius + 1):
            for j in range(-radius, radius + 1):
                target_x, target_y = x + i, y + j
                if 0 <= target_x < self.dim and 0 <= target_y < self.dim:
                    dist = (i**2 + j**2)**0.5
                    gain = 1.0 / (dist + 1.0)
                    v_np[0, 0, target_y, target_x] += impulse * gain
        self.velocity = nd.array(v_np, ctx=self.ctx)

    def update(self):
        """Lei do Campo: Calcula a difusão da onda e o determinismo"""
        f = self.field
        d = self.dim

        # Cálculo dos 4 vizinhos com deslocamento (Shift) e preenchimento (Pad)
        # Isso garante que as matrizes tenham sempre o mesmo shape [1, 1, 132, 132]
        
        # Deslocamentos horizontais e verticais
        up = nd.concat(f[:, :, 1:, :], nd.full((1, 1, 1, d), 0.5, ctx=self.ctx), dim=2)
        down = nd.concat(nd.full((1, 1, 1, d), 0.5, ctx=self.ctx), f[:, :, :-1, :], dim=2)
        left = nd.concat(f[:, :, :, 1:], nd.full((1, 1, d, 1), 0.5, ctx=self.ctx), dim=3)
        right = nd.concat(nd.full((1, 1, d, 1), 0.5, ctx=self.ctx), f[:, :, :, :-1], dim=3)

        # Operador de Laplace (Média dos vizinhos - Centro)
        # É aqui que a "área de estabilidade fluida" é gerada
        laplacian = (up + down + left + right) * 0.25 - f

        # Força da Onda + Força da Âncora (Determinismo)
        acceleration = (laplacian * self.diffusion) + (self.anchor - f) * self.tension
        
        # Integração de Velocidade com amortecimento (Damping/Reverbe)
        self.velocity = (self.velocity + acceleration) * self.damping
        
        # Atualiza a topografia do Hiperplano
        self.field = self.field + self.velocity
        
        # Função Limite (Clip) para estabilidade contra o infinito numérico
        self.field = nd.clip(self.field, 0.001, 0.999)
        
        return self.field

    def get_row_bytes(self, y):
        """Retorna uma linha para o openFrameworks via OSC"""
        return self.field.asnumpy()[0, 0, y, :].astype(np.float32).tobytes()

    def get_energy_level(self):
        """Métrica para telemetria: soma absoluta das velocidades (energia do campo)"""
        return nd.sum(nd.abs(self.velocity)).asscalar()