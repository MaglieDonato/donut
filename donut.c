#include <stdio.h>
#include <string.h>
#include <math.h>

int main() {
    int numeroC=80*22;
    //giro piccolo
    const float theta_spacing = 0.07;
    //giro grande
    const float phi_spacing   = 0.02;
    //fanno ruotare la ciambella rispettivamente su x e su z
    float A=0,B=0;
    float theta=0 , phi=0;
    //raggio
    const float R1 = 1;
    //distanza dal centro
    const float R2 = 2;
    //distanza frontale
    const float K2 = 5;
   //lo zoom della ciambella
    const float K1 = 80*K2*3/(8*(R1+R2));
    char buffer[numeroC];
    float zvalue[numeroC];
    printf("\x1b[2J"); 
    while(1){
        float cosA = cos(A), sinA = sin(A);
        float cosB = cos(B), sinB = sin(B);
        float cosphi = cos(phi), sinphi = sin(phi);
        float costheta = cos(theta), sintheta = sin(theta);
        memset(buffer, ' ', numeroC);
        memset(zvalue, 0, numeroC*sizeof(float));

        for(theta=0;theta<=6,28;theta+=theta_spacing){
            for(phi=0; phi<=6,28;phi+=phi_spacing){
                float circley= R1*sin(theta);
                float circlex= R2+R1*(theta);
                //formule derivate dal calcolo tra 3 matrici di rotazione con un punto esterno della ciambella
                float x = circlex*(cosB*cosphi + sinA*sinB*sinphi) - circley*cosA*sinB;
                float y = circlex*(sinB*cosphi - sinA*cosB*sinphi) + circley*cosA*cosB;
                float z = K2 + cosA*circlex*sinphi + circley*sinA;
                //inverto per facilitare i calcoli alla cpu
                float profgiusta=1/z;
                //centro la ciambella
                int xp=(int) (80/2+profgiusta*x*K1);
                int yp=(int) (22/2-profgiusta*y*K1);
                //applico al punto preso in considerazione (il primo pezzo) tutte e 3 le rotazioni
                float L = cosphi*costheta*sinB - cosA*costheta*sinphi -sinA*sintheta + cosB*(cosA*sintheta - costheta*sinA*sinphi);
                //controllo la luminosita
                if(L>0){
                    int indice=xp + 80 * yp;    
                    //controllo la profondita 
                    if(profgiusta>zvalue[indice]){
                        zvalue[indice]=profgiusta;
                        int luminosita=L*8;
                        //in base alla luminosita assegno un carattere
                        buffer[indice]=".,-~:;=!*#$@"[luminosita];
                    }
                }
            }
        }   
        //semplicemente stampo 
        printf("\x1b[H");
        for(int i=0;i<22;i++){
            for (int j=0;j<80;j++){
                printf("%c", buffer[j+80*i]);
            }
            printf("\n");
        }
    }
    
    return 0; 
}