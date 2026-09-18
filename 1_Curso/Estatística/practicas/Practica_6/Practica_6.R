###ExERCICIO 1

#X="Preferencia de proba escrita"
#X pertenece Ber(p)

n=72; exitos =41 #tamaño da mostra e cantos de estes foron exitos
#nula (Ho): p<= 0.5
#alternativa (Ha): p> 0.5

library (LearningStats)
proportion.test(x= exitos, n= n, p0=0.5, alternative="greater", alpha =0.1)
#alternative ten tres tipos que pode tomar, todos de tipo caracter, "less", "greater", "two.sided"

#T_obs é o estatístico observado na mostra
#RR é a rexión de rexeitamento, neste caso T_obs queda fora da rexión polo que non podemos rexeitar Ho.
#Deste modo, non existen evidencias estatísticamente significativas para afirmar que a maioría do alumnado prefire a poba escrita

#p-valor é a probabilidade da rexión azul da gráfica, se p-valor é menor que alpha rexeitamos Ho, pero se p-valor maior ou igual que alpha non rexeitamos Ho


###EXERCCIO 2

# X="puntución na escala Snellen da agudez visual"
#X pertene N(mu, sigma2)

#Contraste para a media (mu)
#Ho: p<= 0.55
#Ha:  p> 0.55

x=c(0.71, 0.66, 0.64, 0.49, 0.80, 0.67, 0.52, 0.81, 0.55, 0.65)
mu0=0.55 #valor contra o que estamos contrastando
Mean.test(x=x, mu0 = mu0, alternative = "greater", alpha=0.1)
#O T_obs pertence á rexión de rexeitamento, rexeitamos Ho
#Outra maneira é que p-valor é menor que alpha =0.1 polo que se rexeita Ho
#Deste modo, existen evidencias estatísticamente significativas de que a puntuación media é superior a 0.55


###EXERCICIO 3

#X= "tempos de vida do sistema de ventilación" (anos)
#X pertenece N(mu, sigma2)

#Contraste sobre a varianza (sigma2)
#Ho: sigma2=0.5
#Ha: sigma2 =/ 0.5

mostra =c(9.9, 8.7, 10.3, 10.5, 9.6, 9.2, 9.8, 10.9, 9.8)
sigma02 = 0.5
variance.test(x= mostra, sigma02=0.5, alternative="two.sided", alpha=0.01)

#Calcula o p-valor en dúas zonas, 2min{P(xi-cadrado n-1 > Tobs), P(xi-cadrado n-1 < Tobs)}
#T_obs non pertence a RR, pero p-valor é maior que alpha =0.01
#Polo tanto, non existen suficientes evidencias estatísticas significativas e que a varianza dos tempos de vida defira de 0.5, é dicir, podemos asumir que sigma2 é 0.5 anos2


###EXERCICIO 4

#X1= "tempos de execución do algoritmo A"
#X2= "tempos de execución do algoritmo B"
#X1 pertence N(mu1, sigma2) e X2 pertence N(mu2, sigma2), misma varianza

#Ho: mu1=mu2
#Ha: mu1=/ mu2 , existen difernezas significativas en tempos medios de execución?

mostraA= c(12.3, 15.4, 21.7, 17.2, 38.8, 42.1, 10.5, 23.3, 35.6, 28.4)
mostraB= c(21.2, 18.6, 25.1, 14.7, 52.3, 65.2, 40.8, 43.4, 35.6, 42.0)

diffmean.test(x1=mostraA, x2=mostraB, paired=F, var.equal = T, alternative="two.sided", alpha=0.05)
#paired serve para indicar se son dependentes(T) ou independentes(F)
#var.equal para indicar se as varianzas son iguais (T) ou diferentes (F)


###EXERCICIO 5

#Pre="tempo previo de resposta de cada tecnico"
#Pos="tempo posterior de resposta de cada tecnico"
#Pre pertence N(mu1, sigma1), Pos pertence N(mu2, sigma2)

#Ho: mu1<= mu2; Ha: mu1> mu2
Pre =c(68, 77, 94, 73, 37, 131, 77, 24, 99, 629, 116)
Pos=c(95, 90, 86, 58, 47, 121, 136, 65, 131, 630, 104)
diffmean.test(x1=Pre, x2=Pos, paired=T, alternative="greater", alpha=0.01) #a diferenza nas medias é o que imos mirar para ver se ten un nivel de sign do 1%
#T_obs = -1.70054 e RR = [2.76377, +∞), polo que T_obs non pertence á rexion de rexeitamento, e p-value = 0.94007 > α
#Polo tanto, non existen evidencias estatísticas suficientemente significativas para afirmar que o programa de capacitación reduciu o tempo de resposta dos técnicos


###EXERCICIO 6

#G1="que o grupo que traballa en redes non seguras sexa atacado por malware"
#G2="que o grupo que traballa en redes protexidas sexa atacado por malware"
g1=307; exito1=230
g2=75; exito2=30
alfa=0.01
#Ho: p1<=p2; Ha: p1>p2 , p1: proporción de usuarios afectados en redes non seguras
diffproportion.test(x1=exito1, x2=exito2, n1=g1, n2=g2, alternative="greater", alpha = alfa)
#T_obs pertence a RR polo que podemos rexeitar Ho
#Polo tanto, existen evidencias estatísticamente significativas de que a prevalencia de ataques é menor entre os usuarios de redes seguras.


###EXERCICIO 7

#A="porcentaxe de uso da CPU en 30min da version A", A pertence N(mu1, sigma1)
#B="porcentaxe de uso da CPU en 30min da version B", B pertence N(mu2, sigma2)
A=c(34.5, 36.1, 35.9, 33.4, 34.8, 36.2, 35.6, 34.7, 35.0, 34.3, 35.1, 34.9)
B=c(27.8, 28.3, 29.0, 28.5, 28.2, 29.3, 28.7, 29.5, 28.8, 28.4, 29.1, 28.6)
#Ho: sigma1 =/ sigma2; Ha: sigma1 =/ sigma2
diffvariance.test(x1=A, x2=B, alternative = "two.sided", alpha = 0.05)
#T_obs non pertence a RR, e p-valor é menor ca alpha
#Polo tanto, non existen evidencias estatísticas suficientemente significativas para afirmar que as varianzas de uso da CPU entre as dúas versións son significativamente diferentes.
