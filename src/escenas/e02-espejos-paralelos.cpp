// src/escenas/e01-sombras-color.cpp
#include <memory>
#include <escenas.h>
#include <plane.h>
#include <sphere.h>
#include <checker.h>
#include <mirror.h>
void build_scene_02(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(2.0f, 1.6f, 1.5f), // ojo
                   glm::vec3(-6.0f, 0.7f, -1.5f), // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f), // arriba
                   55.0f);                      // fov vertical
                                      
                                      
    scene.set_background(glm::vec3(0.02f, 0.02f, 0.03f)); 

    //piso
    auto floor = std::make_shared<Checker>();
    floor->size = 0.5f;
    floor->kd   = glm::vec3(0.85f, 0.85f, 0.85f);   
    floor->ka   = glm::vec3(0.05f,0.05f, 0.05f);
    floor->kd2  = glm::vec3(0.1f, 0.1f, 0.1f);    
    floor->ka2  = glm::vec3(0.006f, 0.006f, 0.006f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), floor));


    //espejo izquierdo
    auto espejoizq = std::make_shared<Mirror>();
    espejoizq->ka = glm::vec3(0.0f);
    espejoizq->kd = glm::vec3(0.0f);
    espejoizq->ks = glm::vec3(0.0f);
    espejoizq->kr = 0.8f;
    scene.add_object(std::make_shared<Plane>(glm::vec3(-2.5f,0.0f,0.0f), glm::vec3(1.0f, 0.0f, 0.0f), espejoizq));

    //espejo derecho
    auto espejoder = std::make_shared<Mirror>();
    espejoder->ka = glm::vec3(0.0f);
    espejoder->kd = glm::vec3(0.0f);
    espejoder->ks = glm::vec3(0.0f);
    espejoder->kr = 0.8f;
    scene.add_object(std::make_shared<Plane>(glm::vec3(2.5f,0.0f,0.0f), glm::vec3(-1.0f, 0.0f, 0.0f), espejoder));


    //esfera naranja
    auto  esfera= std::make_shared<Diffuse>();
    esfera->ka = glm::vec3(0.05f, 0.02f, 0.0f);
    esfera->kd = glm::vec3(0.9f, 0.45f, 0.05f);
    esfera->ks = glm::vec3(0.5f, 0.5f, 0.5f);
    esfera->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 0.7f, -1.0f), 0.7f, esfera));


    //luz
    scene.add_light(Light(glm::vec3(0.0f, 5.0f, 2.0f), glm::vec3(3.5f, 3.5f, 3.5f)));

    
    scene.set_max_depth(20U);


    // RESPUESTAS A LAS PREGUNTAS:

/* 1. Con kr = 0,8, ¿a partir de qué rebote la contribución de una copia cae por debajo del 1 %?
¿Cuánto aporta todavía la última copia con max_depth = 8?

Si nosotros sabemos que se hace kr^n donde n es la profundidad cierto? necesitamos determinar el brillo de los rebotes hasta que llegue a <= 1%. Osea si nosotros tenemos un kr = 0.8 entonces significa que cada vez que un rayo golpea a un espejo (que en esta escena hace que reboten nomas xq tiene todo en cero) se devuelve solo el 80% de lo que ve, osea de la iluminación no? 

Entonces si quiero resolver esta pregunta lo que tengo que resolver es: 0,8^n <= 0,01 ==> n = 20 

Está bien que el espejo devuelve el 80 % de lo que ve. Pero no es "de la iluminación" de las luces: es el 80 % del color que trae el rayo reflejado, o sea, lo que devuelve trace en esa dirección. Puede ser la esfera, el piso, el fondo u otro espejo. Como los espejos tienen ka=kd=ks=0, no suman nada propio y solo pasan ese 80 %. Por eso la copia que se ve después de n rebotes pesa exactamente 0,8ⁿ.

la ultima copia con 8U aporta aprox un 17%

2. ¿Qué ventaja tendría cortar la recursión cuando el peso acumulado por los rebotes es menor que
un umbral en lugar de usar una profundidad fija?

No es que esos rayos "no lleven luz": pueden pegarle a algo muy iluminado. Lo que pasa es que su peso acumulado, el producto de todos los pesos del camino (kr · kr · …), es tan chico que lo que traigan no puede cambiar el color del píxel de forma visible. Con 8 bits por canal, cualquier cosa por debajo de ~1/255 ya ni siquiera cambia el valor del píxel.

Las dos ventajas
Ahorro (lo que dijiste): las superficies poco reflectantes cortan enseguida. Un vidrio refleja con F ≈ 0,04, así que esa rama ya arranca casi invisible y se corta al toque. En la Escena 8 esto pesa mucho: el árbol es binario y crece como 2ⁿ⁺¹ − 1, pero la mayoría de sus ramas son reflejos de peso ínfimo. Cortándolas, el árbol queda casi lineal.
Calidad (lo que te faltaba): los espejos casi perfectos siguen más lejos que una profundidad fija. En la Escena 2, con profundidad fija 8, la última copia todavía aporta un 17 % y después viene el negro: un corte abrupto. Con un umbral del 1 %, la recursión seguiría hasta el rebote 21 por sí sola y el corte no se notaría.
En resumen, la profundidad fija trata igual a todas las ramas. El umbral gasta rayos donde aportan y los ahorra donde no se ven. La guía lo llama control adaptativo de la profundidad (Hall y Greenberg).

Un detalle que suma puntos
El umbral solo no alcanza. Con kr = 1, el peso nunca baja, y dos espejos perfectos enfrentados recursarían para siempre. Por eso se usan los dos criterios juntos: el umbral corta lo invisible y un max_depth alto queda como red de seguridad.


Respuesta modelo para el parcial
Cada rama se corta cuando su peso acumulado es tan chico que ya no puede cambiar el color de forma visible. Las superficies poco reflectantes cortan enseguida y se ahorran rayos. Los espejos casi perfectos siguen más lejos y se evita el corte abrupto de la profundidad fija. Igual conviene mantener una profundidad máxima como límite, para el caso kr = 1.

 */

}