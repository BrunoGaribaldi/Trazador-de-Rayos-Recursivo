Para cada línea de scan de la imágen y para cada muestra se traza un rayo.

1. Sale el rayo primario: nace en el ojo y pasa por el centro de la muestra. Arranca con `depth = 0`.

2. Primer control: ¿la profundidad pasó `max_depth`? Si sí, devuelve negro y termina sin hacer nada más. Para el rayo primario nunca pasa, pero para los secundarios sí.

3. `find_nearest`: se recorren todos los objetos de la escena, se prueba la intersección con cada uno y se guarda el que tenga el `t` positivo más chico. Osea aca puede pasar que no intersecta, que sí intersecta desde afuera o desde adentro. Como para cada intersección nos guardamos un t, nos quedamos con el más chico.

4. Segundo control: ¿encontró algo? Si no, devuelve el color de fondo y termina. Osea si en find_nearest no se encuentra ninguna intersección xq el rayo justo en esa dirección no tenía ninguna superficie con qué intersecar, entonces se devuelve el background.

5. Encontró algo. Se guardan los datos del impacto: la distancia, el punto, el material, y la normal orientada hacia el lado del que viene el rayo, anotando en `front_face` si venía de afuera o de adentro. Si viene desde afuera entonces es true, si viene desde adentro entonces es false.

6. Este paso es la iluminación local de phong con el agregado de sombras. Es `Scene::local_terms` en el código.

    + Primero que nada se agrega el término ambiental **para cada intersección.** Osea esto se suma para rayos primarios y para rayos secundarios, no hay una versión especial de **trace** para los rayos de reflexión. Entonces en el caso de que en ese punto salga un R e impacte contra otro objeto, en ese objeto se vuelve hacer iluminación local y se vuelve a sumar el ambiental ahí.

    + Una vez hecho eso, nos faltan dos términos que son el difuso y el especular. Para ello, como nosotros para las ecuaciones de phong necesitamos que la fuente emisora de luz y que esté descubierta que no haya nada entre medio porque sino habría sombra en ese punto. Para calcular esto, en el trazador de rayos tenemos L. Se tira un L por cada fuente de luz, corrido `+ε·n` para no chocar consigo mismo y evitar el acné, en cada intersección. Por lo tanto para cada intersección se van a calcular tantos phong como fuentes de luz haya. Osea es impreciso decir tantos phong como fuentes de luz haya xq phong incluye el ambiental tambien. El ambiental se cuenta una vez; lo que se repite por luz es el par difuso + especular por cada fuente de luz que no se vea obstruida.

      Si esa L se obstruye, no se suma el difuso ni el especular *de esa luz*. En caso contrario se calculan ambiental, especular y difuso (pero acá hay un pero y lo vemos en el siguiente punto). ¿Cómo obtenemos la dirección del rayo L? La dirección del rayo de sombra sale de la misma regla de siempre, destino menos origen: se resta la posición de la luz menos el punto de intersección y se normaliza.

      ```cpp
      glm::vec3 s = L.pos() - h.p;      // vector del punto hacia la luz
      const float dist = glm::length(s); // distancia hasta la luz
      s /= dist;                         // normalizado
      ```
      De esa misma resta salen las dos cosas que se necesitan: la dirección s, que es el vector que usa el término difuso en (n·s), y la distancia dist, que sirve para dos cosas más, la atenuación fatt y la comparación de bloqueo. El origen del rayo no es P sino P + ε·n, corrido hacia afuera para que no choque contra la propia superficie por redondeo.

      Después se lanza ese rayo y acá viene lo importante: no alcanza con preguntar si hay intersección. El rayo de sombra, como cualquier rayo, es infinito y no se detiene en la luz, sigue de largo. Entonces encuentra cosas que están detrás de la fuente, y esas no tapan nada.

      si no encuentra nada la luz llega y no hay nada en el camino.
      h.t < dist	el objeto está entre el punto y la luz: tapa
      h.t >= dist	el objeto quedó detrás de la luz: no tapa

        > ¿Y en el caso de que la intersección sea dentro del objeto por ejemplo una esfera? En la cara interna del vidrio no se lanza ningún L. El ternario de local() corta antes de llamar a local_terms, que es donde viven los rayos de sombra. El rayo que viaja adentro del vidrio devuelve negro de local y sigue sólo con R y T. n la cara externa sí, uno por luz, como en cualquier material. Son los que pintan el brillo especular del vidrio. Un objeto difuso adentro del vidrio se comporta normal: lanza su L, y ese rayo cruza las paredes de vidrio acumulando transparency por cada una. Con dos paredes y 0.9, llega el 81 % de la luz.
        > Desde donde se lanza L no es lo mismo que qué atraviesa L. La cara interna del vidrio no se lanza ninguna L porque los L olo se lanzan dentro de local_terms. Y el vidrio solo lo llama si el rayo llegó desde afuera (dielectric.cpp:6):
        ```cpp
        return h.front_face ? scene.local_terms(r, h).specular : glm::vec3(0.0f);
        ```
        > L se aplica una vez por cara. El bucle de light_transmission no sabe qué es una "esfera". En cada vuelta busca la próxima superficie en dirección a la luz, multiplica por el shadow_transmission() de su material y sigue de largo. 
        
        ![alt text](image.png)

        > O sea: 0.8² × 0.9² ≈ 0.52. Llega el 52 % de la luz. Si las dos esferas tuvieran 0.9, sería 0.9⁴ ≈ 0.66. Solo cuentan las caras que están entre el punto y la luz. Si una esfera está detrás de la luz, la condición h.t >= dist la ignora. No confundas con la atenuación por distancia (fatt). Esa se aplica una sola vez por luz, con la distancia total del punto a la luz, en L.attenuation(dist). No depende de cuántas caras cruce. Las dos se multiplican al final:

        ```cpp
        Li = L.color() * (L.attenuation(dist) * visibility);
        ```



    + El material va a decidir básicamente 2 cosas.

      a) `local()` decide qué términos de Phong entran en la intensidad.

        - Difuso (diffuse en el código) usa los tres.
        - Espejo (mirror) usa los tres.
        - Checker usa los tres.
        - Vidrio (dielectric) **desde afuera** usa solo el especular (sólo brillo, no usa el difuso ni ambiente). **Desde adentro** no calcula nada de phong.

      b) `secondary()` decide qué rayos salen y con qué peso.

        - Difuso y checker no tienen rayos secundarios. La recursión corta allí.
        - Espejo (Mirror) sólo tiene reflexión R con un peso kr. Supongamos que el paso sea 0,8 entonces se va a reflejar un 80% de la intensidad.
        - Dielectric usa R y usa el rayo de refracción T con reflexión R F y refracción T 1-F calculados con schlik usando ior. **En el caso de reflexión interna total,** sólo queda R con peso 1. Los orígenes se corren, `+ε·n` para el reflejado y `−ε·n` para el refractado

      x) Dijimos que si esa L se obstruye, no se suma difuso ni especular en esa luz, pero eso en el caso de que no sea dieléctrico (material del objeto que está tapando el punto que estamos evaluando). Un material opaco devuelve 0 (osea shadow_transmission() = 0) y corta ahí, no se calcula las componentes difusas y especulares. Pero en el caso de que el material sea dieléctrico devuelve **transparency**. Por ejemplo, una esfera de vidrio maciza tiene dos superficies (entrada y salida, L choca con el objeto en el borde externo y en el borde interno para salir), así que con **transparency = 0.9 llega 0.9 × 0.9 = 0.81.** Atenúa el difuso y el especular de esa luz al igual que la atenuación por distancia. Entonces al momento de calcular phong, se agrega esa nueva componente visibility multiplicándose. la ecuación quedaría como:\
      **phong = Iamb + Idif + Ispec**\
      **Ispec = ks * visibility * fatt * (v . r)^shininess * color**\
      **Idif = kd * visibility * fatt * (n . s) * color**

      Visibility sólo afecta a L, no afecta ni a R ni a T. Es un número puesto a mano que reemplaza el cálculo de cuánta luz realmente atraviesa el vidrio.

      Resumen:

      ![alt text](image-1.png)


      ![alt text](image-2.png)

      osea que enrealidad lo que hacen los R adentro de la esfera es ir rebotando y sacando T para afuera, porque no se calcula iluminación local dentro


      ![alt text](image-3.png)
      

7. Por cada rayo secundario se vuelve al paso 2, con `depth + 1`. Es la recursión, ya sea para T o para R.

8. Cada una de esas llamadas termina devolviendo un color.

    Es facil pensá que al final, la ecuación general que usamos es:

    **I = phong + kr * I(R) + kt * I(T)**

    Donde kr en mirror tiene un valor fijo y en dielectric tiene o 1 para reflexión interna total o F y kt vale 1-F para el dieléctrico o cero para reflexión interna total.

    Entonces al final de la recursión, tendríamos algo como:\
    **I = phong + kr * [phong + kr * I(R) + kt * I(T)] + kt * [phong + kr * I(R) + kt * I(T)]**

    \
    recordá que kr y kt de adentro de cada corchete no son los mismos que los de afuera. Son los del objeto donde pega ese rayo R o T, que puede tener otro material.

9. Se devuelve ese total hacia arriba, a quien hizo la llamada. Si era el rayo primario, ese es el color de la muestra.

10. Ya fuera de la recursión: el color de la muestra se recorta a [0,1], se promedia con las demás muestras del píxel para hacer el sobremuestreo para aliasing, y al escribir el PNG se le aplica la corrección gamma 2.2.



COSITA INTERESANTE DE PRÁCTICO
Cada objeto de la escena indica el tipo de material que usa y cuánto valen los parámetros para el
mismo, siguiendo la misma nomenclatura que la usada en los talleres:
Diffuse: modelo de Phong completo: ka, kd, ks y shininess.
Checker: textura tipo tablero en el plano xz, con casillas de lado size. Tiene los mismos pará-
metros que Diffuse y en las casillas alternas reemplaza ka y kd por ka2 y kd2, por lo que el
brillo, si se indica, es el mismo en todas las casillas. En las escenas de este práctico no se indica
ks, que vale 0 por defecto, por lo que el tablero no tiene brillo.
Mirror: los parámetros de Phong más kr, que representa el peso del rayo reflejado (la fracción
de la luz que llega por la dirección reflejada, como en el modelo de Whitted).
Dielectric: tiene los parámetros índice de refracción ior, fracción de luz que deja pasar cada
superficie que cruza un rayo de sombra (transparency) y término especular de Phong (ks y
shininess). No usa ka ni kd. El índice es relativo: es el del medio de adentro de la superficie
dividido el de afuera, por lo que en un objeto macizo rodeado de aire coincide con el índice del
material. El reparto entre el rayo reflejado (peso F) y el refractado (peso 1 −F) se calcula en
cada intersección con la aproximación de Schlick.


![alt text](image-4.png)




Tema triangulos:
> La idea es simple: el trazador no tiene una primitiva "rectángulo", solo Plane (infinito), Sphere y Triangle. Para hacer una pared finita, se arma el rectángulo con dos triángulos. Dónde estan las paredes del práctico 3 visto desde arriba:

![alt text](image-5.png)

Cada pared es un rectángulo vertical en un plano x fijo: x = −3 la izquierda, x = 3 la derecha.
Va de y = 0 a 5, o sea de 5 unidades de alto, desde el piso.
Va de z = −12 a 14: 26 de largo, a lo largo del pasillo.

![alt text](image-6.png)


Los dos triángulos
Se corta el rectángulo por la diagonal a–c:

a-b-c es la mitad de abajo a la izquierda.
a-c-d es la mitad de arriba a la derecha.
Juntos tapan el rectángulo entero, sin huecos ni superposición. La regla para cualquier rectángulo: con los vértices en orden de borde, los triángulos son a-b-c y a-c-d, los dos arrancan en a y comparten la diagonal a–c.

Error típico: usar a-b-c y b-c-d. Esos dos triángulos no comparten diagonal: se superponen en una parte y dejan un hueco triangular en otra.

En el código: 

```cpp
// material: casi un espejo puro (refleja el 90 %, apenas un poquito de difuso)
auto pared = std::make_shared<Mirror>();
pared->ka = glm::vec3(0.0f);
pared->kd = glm::vec3(0.02f);
pared->ks = glm::vec3(0.0f);
pared->kr = 0.9f;

// pared izquierda: x = -3
glm::vec3 a_izq(-3.0f, 0.0f,  14.0f);
glm::vec3 b_izq(-3.0f, 0.0f, -12.0f);
glm::vec3 c_izq(-3.0f, 5.0f, -12.0f);
glm::vec3 d_izq(-3.0f, 5.0f,  14.0f);
scene.add_object(std::make_shared<Triangle>(a_izq, b_izq, c_izq, pared));  // a-b-c
scene.add_object(std::make_shared<Triangle>(a_izq, c_izq, d_izq, pared));  // a-c-d

// pared derecha: igual, con x = 3

```



Cómo el trazador "choca" un triángulo
Lo hace en dos pasos (triangle.h):

Busca dónde el rayo cruza el plano del triángulo, igual que con Plane.
Se fija si ese punto cae adentro del triángulo, usando coordenadas baricéntricas (u, v): está adentro si u ≥ 0, v ≥ 0 y u + v ≤ 1. Si cae afuera, ese triángulo no cuenta.
La normal sale del producto vectorial (b − a) × (c − a). Como set_face la da vuelta hacia el lado del rayo, el orden de los vértices no cambia la imagen. Esa es la pregunta 3 de esta escena.



