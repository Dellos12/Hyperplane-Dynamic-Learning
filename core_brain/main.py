# %%
import time
from pythonosc import udp_client
from engine import HyperplaneEngine
import random
# %%

def main():
    client = udp_client.SimpleUDPClient("127.0.0.1", 12345)
    # Reduzimos a tensão para a onda viajar mais longe
    engine = HyperplaneEngine(dim=132, damping=0.98, tension=0.015, diffusion=0.4)

    print("Gerando Rajadas Fluídas no Hiperplano...")

    try:
        while True:
            # Injeta rajadas de pressão (positivas e negativas)
            if random.random() > 0.92:
                tx, ty = random.randint(10, 120), random.randint(10, 120)
                impulse = random.uniform(-0.5, 0.5)
                # Raio 3 cria uma "frente de onda" visível
                engine.inject_signal(tx, ty, impulse, radius=3)

            engine.update()

            for y in range(132):
                client.send_message("/hyperplane/row", [y, engine.get_row_bytes(y)])
            
            time.sleep(1/60)
    except KeyboardInterrupt:
        print("Finalizado.")

if __name__ == "__main__":
    main()