
# Hyperplane Dynamic Learning

Este projeto implementa um **Aproximador Universal de Funções** baseado em física de ondas e campos de tensão geométrica. O objetivo é criar um sistema que "medita" sobre dados de telemetria (IoT/Matemática) para localizar e solidificar padrões em um hiperplano de 132x132.

## 🚀 O Conceito
Diferente de IAs tradicionais, este modelo utiliza a **Matemática do Laplaciano** para criar propagação de sinais e **Âncoras Dinâmicas** para aprendizado contínuo. O determinismo é mantido através de leis de conservação de energia, impedindo que o sistema se perca no infinito numérico.

## 🛠️ Estrutura do Projeto
- `core_brain/`: Motor de física em Python usando MXNet.
- `visualizer_of/`: Visualizador 3D em C++ usando openFrameworks e ofxOsc.

## 📡 Funcionamento
1. A **Engine** (Python) calcula a dinâmica de fluidos e propagação de ondas.
2. Os dados são enviados via **OSC** para o visualizador.
3. O **Visualizador** (openFrameworks) renderiza a topografia do aprendizado em tempo real com réguas de medição.

## 🎹 Comandos do Visualizador
- `S`: Salva um snapshot do conhecimento atual (Âncora).
- `Mouse`: Navegação 3D pelo campo de dados.
