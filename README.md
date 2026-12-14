# Motores Gráficos

Proyecto desarrollado en Unreal Engine 5.8 utilizando C++ y Blueprints.

## Demo

[![Watch the gameplay demo](https://img.youtube.com/vi/dEKT1R66vPg/maxresdefault.jpg)](https://www.youtube.com/watch?v=dEKT1R66vPg)

## GameMode y personaje jugable

Se ha creado un `GameMode` propio en C++ mediante la clase:

- `AMyGameMode`

A partir de esta clase se ha creado el Blueprint:

- `BP_MyGameMode`

Este GameMode utiliza como personaje principal:

- `BP_PlayerCharacter`

El personaje está basado en la clase C++:

- `APlayerCharacter`

También se ha creado un mapa básico utilizado como escenario principal del proyecto.

## Movimiento y cámara

El movimiento del personaje está implementado en C++ utilizando el sistema `Enhanced Input`.

Se han creado las siguientes acciones de entrada:

- `IA_Move`
- `IA_Look`

Y un contexto de entrada:

- `IMC_Player`

El personaje puede desplazarse utilizando las teclas WASD.

El movimiento se calcula en función de la orientación de la cámara, permitiendo que el personaje avance en la dirección hacia la que está mirando el jugador.

La cámara se controla mediante el movimiento del ratón y utiliza:

- `AddControllerYawInput`
- `AddControllerPitchInput`

La lógica de movimiento y cámara se encuentra en `PlayerCharacter.cpp`.

## Animaciones Idle y Run

Se ha creado un Animation Blueprint:

- `ABP_PlayerCharacter`

El personaje calcula en C++ su velocidad horizontal mediante:

`GetVelocity().Size2D()`

Este valor se expone al Animation Blueprint mediante la variable:

- `Speed`

La máquina de estados del Animation Blueprint utiliza esta variable para cambiar entre:

- Idle
- Run

De esta forma, el personaje reproduce la animación Idle cuando está parado y la animación Run cuando se encuentra en movimiento.

## Salto y disparo

### Salto

Se ha creado la acción:

- `IA_Jump`

El salto se gestiona desde C++ utilizando las funciones propias de `ACharacter`:

- `Jump()`
- `StopJumping()`

El Animation Blueprint utiliza el estado `Is Falling` del componente `CharacterMovement` para detectar cuándo el personaje se encuentra en el aire y reproducir la animación de salto.

### Disparo

Se ha creado la acción:

- `IA_Shoot`

El disparo se gestiona desde C++ mediante:

- `StartShooting()`
- `StopShooting()`

La animación de disparo utiliza un `Animation Montage`.

Se ha creado un Slot específico:

- `UpperBody`

y se utiliza un nodo `Layered Blend Per Bone` para permitir que la animación de disparo afecte principalmente a la parte superior del cuerpo mientras las piernas continúan reproduciendo las animaciones de locomoción.

De esta forma, el personaje puede correr y disparar simultáneamente.

Mantener pulsado el botón izquierdo del ratón mantiene la animación de disparo activa, y al soltarlo el Montage se detiene.

## Sistema de disparo mediante Line Trace

Primero se realiza un trace desde la cámara para determinar el punto al que está apuntando el jugador.
Posteriormente se realiza el disparo real desde el socket `MuzzleSocket` situado en el cañón del rifle hacia el punto determinado anteriormente.

El personaje también rota hacia la dirección de apuntado al disparar.

Se han añadido las siguientes propiedades configurables:

- WeaponDamage: daño realizado por cada impacto.
- FireRate: intervalo entre disparos.

El Fire Rate utiliza un Timer para impedir que mantener pulsado el botón de disparo aplique daño una vez por frame.

También se ha añadido una cruceta mediante: WBP_Crosshair que se muestra permanentemente en el centro de la pantalla.

## Plataformas móviles

Se ha creado la clase C++ `AMovingPlatform` y su correspondiente Blueprint reutilizable.

Las plataformas disponen de dos puntos configurables:

- PointA
- PointB

Cada plataforma se desplaza continuamente entre ambos puntos.

El movimiento incorpora:

- Aceleración progresiva al comenzar.
- Velocidad máxima configurable.
- Frenado progresivo al aproximarse al destino.

Pausa configurable en ambos extremos.

En el escenario se utilizan:

- 2 plataformas con movimiento vertical.
- 1 plataforma con movimiento horizontal.

## Puertas interactuables

Se ha creado la clase `ADoorActor`.

El jugador puede interactuar con una puerta cuando se encuentra dentro de su zona de interacción.

Se ha creado la acción `IA_Interact` asociada a la tecla `E`.

La puerta detecta al jugador mediante un BoxComponent.

Cuando el jugador está suficientemente cerca, la puerta se registra como la puerta actualmente interactuable.

Al pulsar E:

- Si está cerrada, se abre;
- Si está abierta, se cierra.

La rotación de la puerta se interpola progresivamente para conseguir un movimiento suave.

## Enemigos y sistema de daño

Se ha creado la clase `AEnemyActor`.

Los enemigos son actores estáticos representados mediante un Static Mesh. Creados personalmente con Blender y cierto soporte de la IA.

Cada enemigo dispone de una cantidad configurable de vida `Health`. Al llegar a cero mediante los impactos del player, se destruye.

## Portal

Se ha creado la clase `APortalActor`.

Los portales funcionan como parejas enlazadas, Cada instancia dispone de una referencia que indica cuál es su portal de destino.
Permiten realizar un teletransporte bidireccional.

El jugador es detectado mediante un BoxComponent.

Al atravesar el portal:

Se teletransporta hasta el portal enlazado.

Aparece delante del portal de salida.

El personaje rota siguiendo la dirección de salida.

Se aplica un pequeño cooldown para impedir que el jugador sea teletransportado inmediatamente de vuelta al portal anterior.

Visualmente, cada portal está construido utilizando dos Torus (creados con blender) y una con un material animado (una imagen también creada con IA).

El material utiliza desplazamiento de coordenadas mediante un Panner, generando un efecto de energía en movimiento.

## Arma

Se ha añadido un rifle como `Static Mesh` al personaje.

El arma está acoplada mediante un socket al esqueleto del personaje, permitiendo que siga correctamente el movimiento de la mano.

También se ha creado y configurado un material para el rifle utilizando las texturas disponibles:

- Base Color
- Normal
- Occlusion / Roughness

El mesh del arma proviene gratuitamente del FAB de Epic:
(`https://www.fab.com/listings/8e200050-3158-4762-b297-f785b5b1533d`)

Mientras que el Mesh del personaje puede encontrarse en Mixamo:
(`https://www.mixamo.com/`)

Los assets del mapa (son de pago, aunque yo dispongo de ellos):
https://www.fab.com/listings/60cf60a7-3646-40ed-bdc9-0159eefb9db0

También se han incorporado nuevos assets gratuitos procedentes del FAB de Epic para ampliar la ambientación y decoración del escenario:

- https://www.fab.com/listings/8b4bcd8e-c234-433d-905b-29676e29340e
- https://www.fab.com/listings/c4b27559-0f23-4a97-9889-b6eb1f625af3

## Iluminación del escenario

Se ha añadido iluminación artificial tanto en el exterior como en el interior de las edificaciones del escenario.

### Iluminación exterior

Se ha creado un Blueprint reutilizable:

- `BP_StreetLight`

Este Blueprint incorpora el modelo de la farola y un componente `SpotLight` orientado hacia el suelo.

Se han configurado propiedades como la intensidad, temperatura, radio de iluminación, ángulo del cono y dispersión volumétrica de la luz.

De esta forma, las farolas iluminan las zonas exteriores del escenario y permiten apreciar los haces de luz gracias a la niebla volumétrica.

### Iluminación interior

Se han utilizado Blueprints con componentes `PointLight` para iluminar el interior de las edificaciones.

Al contrario que los Spot Light, los Point Light emiten luz en todas las direcciones, permitiendo iluminar los espacios interiores de forma más uniforme.

El uso de Blueprints permite reutilizar estos elementos de iluminación en diferentes puntos del escenario.

## Ciclo de día y noche

Se ha creado un Blueprint:

- `BP_DayNightCycle`

Este Blueprint permite simular un ciclo continuo de día y noche mediante la rotación del `DirectionalLight`, que representa la iluminación solar del escenario.

Se utilizan las siguientes variables:

- `SunLight`: referencia al Directional Light del escenario.
- `SunSpeed`: velocidad de rotación del sol.

Mediante `Event Tick` se multiplica el valor `Delta Seconds` por `SunSpeed` para calcular la rotación que debe aplicarse en cada frame.

El resultado se aplica al eje Y (Pitch) mediante los nodos:

- `Make Rotator`
- `Add Actor Local Rotation`

De esta forma, el sol gira continuamente, simulando las diferentes fases del día: amanecer, mediodía, atardecer y noche.

La velocidad del ciclo es configurable y la utilización de Delta Seconds permite que el movimiento sea independiente de la tasa de frames.

El cielo y la iluminación ambiental se actualizan dinámicamente conforme cambia la orientación del sol.

La iluminación artificial permanece activa durante todo el ciclo.

## Ambientación y efectos atmosféricos

Se han utilizado diferentes sistemas nativos de Unreal Engine para mejorar la ambientación y conseguir una mayor coherencia visual en el escenario:

- `Directional Light`: iluminación solar dinámica.
- `Sky Light`: iluminación ambiental con Real Time Capture.
- `Sky Atmosphere`: representación del cielo y dispersión atmosférica de la luz solar.
- `Volumetric Cloud`: representación de las nubes volumétricas.
- `Exponential Height Fog`: generación de niebla ambiental y volumétrica.
- `Post Process Volume`: ajustes de exposición y efectos visuales.

La niebla volumétrica permite aportar profundidad al escenario y visualizar los haces de luz generados por las farolas.

La exposición automática permite adaptar la luminosidad del escenario a las diferentes condiciones de iluminación durante el ciclo de día y noche.

## Sistema de lluvia pseudoaleatoria mediante Niagara

Se ha implementado un efecto climático de lluvia utilizando el sistema de partículas `Niagara FX` de Unreal Engine.

Se ha creado un sistema Niagara:

- `NS_Rain`

Y su correspondiente material:

- `M_Rain`

Las partículas se generan dentro de una región situada por encima del personaje, utilizando una velocidad negativa en el eje Z para simular la caída de las gotas de lluvia.

El sistema Niagara está incorporado al Blueprint del personaje mediante un componente:

- `RainFX`

De esta forma, el emisor acompaña al personaje durante su desplazamiento, evitando tener que generar partículas de lluvia sobre toda la superficie del mapa.

La aparición y duración de la lluvia se gestionan mediante Blueprint utilizando los eventos:

- `StartRain`
- `StopRain`

Se utilizan los nodos `Random Float in Range` y `Delay` para determinar de forma pseudoaleatoria tanto el tiempo de espera hasta la siguiente lluvia como su duración.

El sistema Niagara se activa y desactiva mediante los nodos `Activate` y `Deactivate`, repitiendo continuamente este proceso durante la partida.

El sistema meteorológico funciona de forma independiente al ciclo de día y noche, permitiendo que llueva en cualquier momento.

## Sistema de menús e interfaz de usuario

Se ha implementado un sistema de menús interactivos utilizando `UMG (Unreal Motion Graphics)` y Blueprints.

Se han creado los siguientes Widget Blueprints:

- `WBP_MainMenu`
- `WBP_PauseMenu`
- `WBP_Settings`

Todos los menús comparten un mismo diseño visual, siguiendo una estética industrial acorde con la ambientación del escenario.

### Menú principal

Se ha creado un mapa independiente para el menú principal:

- `L_MainMenu`

Y su correspondiente GameMode:

- `BP_MenuGameMode`

El menú principal se muestra automáticamente al iniciar el juego y dispone de las siguientes opciones:

- Play: carga el mapa jugable mediante `Open Level`.
- Settings: permite acceder al menú de configuración.
- Quit: permite cerrar el juego mediante `Quit Game`.

Se utilizan los nodos `Set Input Mode UI Only` y `Set Input Mode Game Only` para gestionar el control del ratón y el teclado durante la navegación entre el menú y el escenario jugable.

### Menú de pausa

Se ha creado la acción de entrada:

- `IA_Pause`

Esta acción está asociada a la tecla Escape dentro del contexto de entrada `IMC_Player`.

Al pulsar esta tecla durante la partida, se muestra el menú de pausa y se detiene el juego mediante el nodo `Set Game Paused`.

El menú dispone de las siguientes opciones:

- Resume: reanuda la partida.
- Settings: permite modificar la configuración del juego.
- Main Menu: permite regresar al menú principal.
- Quit: permite cerrar el juego.

Al reanudar la partida, se oculta el cursor y se devuelve el control al personaje.

### Menú de configuración (Settings)

Se ha creado un menú de configuración reutilizable, accesible tanto desde el menú principal como desde el menú de pausa.

Este menú permite modificar dos parámetros del juego:

#### Volumen del sonido

Se utiliza un `Slider` con valores comprendidos entre 0 y 1, representando un volumen del 0 % al 100 %.

Para gestionar el volumen se utilizan los siguientes recursos:

- `SC_Master`: Sound Class.
- `SM_Master`: Sound Mix.

Mediante el nodo `Set Sound Mix Class Override` se modifica dinámicamente el volumen de los sonidos asociados a esta clase.

#### Resolución de pantalla

Se utiliza un `Combo Box` que permite seleccionar entre diferentes resoluciones:

- 1280x720
- 1600x900
- 1920x1080
- 2560x1440

La resolución se gestiona mediante el sistema nativo `Game User Settings` de Unreal Engine. Si la resolución que tiene el jugador en ese momento no existe en el dropdown list, la añade.

Se utilizan los nodos `Set Screen Resolution`, `Apply Settings` y `Save Settings` para aplicar y guardar la configuración seleccionada.

El botón Apply permite aplicar la configuración y el botón Back permite regresar al menú desde el que se ha accedido a Settings.

## Controles

- W / A / S / D: Movimiento
- Ratón: Cámara
- Espacio: Saltar
- Botón izquierdo del ratón: Disparar
- E: Interactuar
- Escape: Abrir menú de pausa