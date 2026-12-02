/*
- EDUBOT HELLO WORLD EXAMPLE
- @Author: Maik Basso <maik@maikbasso.com.br>
*/
#include <iostream>
#include <cmath>
#include <iostream>
#include "libs/EdubotLib.hpp"
EdubotLib *edubotLib = new EdubotLib();
bool voltando=false;
double caminho[100][2]={0};
int passou[100]={0};
int pAgora=0;
#define VELOCIDADE_MOVE 0.3
#define esquerda 0
#define direita 6
#define xVetor 0
#define yVetor 1
#define anguloEsquerda -90
#define anguloDireita 90
#define frente 3
#define ANGULO_CORRECAO 0  
#define TEMPO_CORRECAO_MS 0
#define TEMPO_ESPERA_MS 2000


void salvarCordenadas(){

		if(voltando==false){
	static int flag=0;
	caminho[flag][0]=edubotLib->getX();
	caminho[flag][1]=edubotLib->getY();
	}}
void andarFrente(int TEMPO_PASSO_MS) {
	edubotLib->move(VELOCIDADE_MOVE);
	edubotLib->sleepMilliseconds(TEMPO_PASSO_MS);

	edubotLib->rotate(ANGULO_CORRECAO);
	edubotLib->sleepMilliseconds(TEMPO_CORRECAO_MS);
}

int main() {
	// try to connect on robot
	if (edubotLib->connect()) {
		while (1) {
			// Waits for two seconds
			edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);
			
			// Apenas sensores laterais (S0 e S6) e frontal (S3)
			int sonaresSelecionados[] = {0, 3, 6};
			for (int i : sonaresSelecionados) {
				std::cout << "S" << i << ": " << edubotLib->getSonar(i) << "m, ";
			}
			
			// bumpers
			for (int i = 0; i < 4; i++) {
				std::cout << "B" << i << ": " << (edubotLib->getBumper(i) == true ? "true" : "false") << ", ";
			}

			std::cout << "leftcount: " << edubotLib->getEncoderCountLeft() << ", ";
			std::cout << "rightcount: " << edubotLib->getEncoderCountRight() << ", ";
			std::cout << "dt(looptime): " << edubotLib->getEncoderCountDT() << ", ";

			std::cout << "x: " << edubotLib->getX() << ", ";
			std::cout << "y: " << edubotLib->getY() << ", ";
			std::cout << "theta: " << edubotLib->getTheta();

			
			std::cout << std::endl;

			if((edubotLib->getSonar(esquerda)>=1.5)&&edubotLib->getSonar(frente)<0.5){
				edubotLib->rotate(anguloEsquerda);
				edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);
				passou[pAgora]++;
				pAgora++;
				
				}
				else if((edubotLib->getSonar(direita)>=1.5)&&edubotLib->getSonar(frente)<0.5){
				edubotLib->rotate(anguloDireita);
				edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);
				passou[pAgora]++;
				pAgora++;
				
				}
				else if((edubotLib->getSonar(direita)>=2)){
					voltando =true;
					
					}

				int tempoFrente= abs((edubotLib->getSonar(frente)-0.2)/VELOCIDADE_MOVE)*1050;
			if(voltando==false&&edubotLib->getSonar(frente)>0.2) {
	edubotLib->move(VELOCIDADE_MOVE);
	edubotLib->sleepMilliseconds(tempoFrente);
	
	}
	if (voltando==true){
	edubotLib->move(VELOCIDADE_MOVE*(-1));
	edubotLib->sleepMilliseconds(tempoFrente);
		
		}
/*			
			for(int j=1; j<5; j++){
				for(int i=0;i<4;i++){//faz o quadrado
					andarFrente(j*TEMPO_ESPERA_MS*j);

					edubotLib->rotate(90);
			
			edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);
			}}/*
			
			/*
			- Function neutral
			- put the motors in the neutral state
			*/
			edubotLib->neutral();
			// Waits for two seconds for processes to reflect on the robot
			edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);

			/*
			- Function stop
			- Stop the motors / break
			*/
			edubotLib->stop();
			// Waits for two seconds for processes to reflect on the robot
			edubotLib->sleepMilliseconds(TEMPO_ESPERA_MS);

			/*
			- Function disconnect
			- disconnect from robot
			- Important to user EVER
			*/
			// 
		}}
	
	edubotLib->disconnect();
	
	return 0;
}