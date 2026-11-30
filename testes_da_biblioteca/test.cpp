#include <cstdio>
#include <cmath>
#include "../firmware/tvc_esp32/libTVCAdapt.h"
typedef TVCActuatorAdapter A;
int pass=0,fail=0;
void chk(const char*n,float got,float exp,float tol=1e-3f){bool ok=fabsf(got-exp)<=tol||(std::isnan(exp)&&std::isnan(got));printf("%-62s got=%9.4f exp=%9.4f %s\n",n,got,exp,ok?"OK":"FALHA");ok?pass++:fail++;}
A::Config base(){A::Config c; c.max_slew_rate=0; return c;}
A::ServoOutput run(A::Config c,float ux,float uz,float dt=0.002f){A a;a.begin(c);A::ControlSignal s{ux,uz};return a.update(s,dt);}
int main(){
 A::Config c=base();
 chk("T1 entrada nula -> centro 90",run(c,0,0).angle_x,90);
 chk("T2 R=1: u_x=10 -> 100",run(c,10,0).angle_x,100);
 chk("T3 saturacao: u_x=30 -> 90+19",run(c,30,0).angle_x,109);
 chk("T4 saturacao negativa: u_z=-30 -> 90-19",run(c,0,-30).angle_z,71);
 c=base(); c.linkage_ratio=2; float e=asinf(2*sinf(19*M_PI/180))*180/M_PI;
 chk("T5 R=2, d=19: arcsin(2 sin19) [nao linear]",run(c,19,0).angle_x-90,e);
 printf("    (aproximacao linear daria 38.000; diferenca = %.3f graus)\n",e-38);
 c=base(); c.linkage_ratio=2; c.max_deflection=45;
 chk("T6 R=2, d=40: R sin d >1 -> servo satura em 90 (180)",run(c,40,0).angle_x,180);
 c=base(); c.k_cross_xz=0.1f;
 chk("T7 acoplamento k_xz=0.1: u_x=5,u_z=10 -> 5+1",run(c,5,10).angle_x-90,6);
 c=base(); c.servo_x_dir=-1;
 chk("T8 polaridade invertida: u_x=10 -> 80",run(c,10,0).angle_x,80);
 c=base(); c.servo_x_offset=-3;
 chk("T9 trim -3: u_x=0 -> 87",run(c,0,0).angle_x,87);
 c=base(); c.max_slew_rate=300; {A a;a.begin(c);A::ControlSignal s{19,0};
 chk("T10 slew 300 graus/s, dt=2ms: 1o passo = 0.6",a.update(s,0.002f).angle_x-90,0.6f);
 float x=0;for(int i=0;i<200;i++)x=a.update(s,0.002f).angle_x; chk("T11 slew: apos 0,4 s chega a 19",x-90,19);}
 c=base(); c.servo_x_center=175;
 chk("T12 clamp final: centro 175 + 10 -> 180",run(c,10,0).angle_x,180);
 // reconfiguracao em execucao sem reiniciar
 c=base(); {A a;a.begin(c);A::ControlSignal s{10,0}; a.update(s,0.002f); A::Config c2=c; c2.linkage_ratio=1.5f; a.updateConfig(c2);
 float exp=90+asinf(1.5f*sinf(10*M_PI/180))*180/M_PI; chk("T13 updateConfig em execucao: R 1->1.5",a.update(s,0.002f).angle_x,exp);}
 // robustez
 c=base(); chk("T14 entrada NaN -> tratada como 0 (centro 90)",run(c,NAN,0).angle_x,90); chk("T15 entrada infinita -> centro 90",run(c,INFINITY,0).angle_z,90);
 printf("\n%d OK, %d falhas\n",pass,fail);
 // tempo de execucao no host
}
