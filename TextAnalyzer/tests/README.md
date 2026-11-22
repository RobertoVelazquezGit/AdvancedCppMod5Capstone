# Pruebas de TextAnalyzer sin frameworks

## Ejecutar

1. Abre `RunConfig.h` y deja `FILE_HANDLING_RUN_TESTS` en `1`.
2. Compila TextAnalyzer y ejecÃºtalo desde Visual Studio (Ctrl+F5).
3. Comprueba el resumen: `10 passed, 0 failed`.
4. Repite la ejecuciÃ³n cuando quieras; cada ejecuciÃ³n crea y elimina sus propios archivos temporales.

Para volver a la aplicaciÃ³n, desactiva todas las suites (valor `0`) y recompila.
El main ejecuta la aplicaciÃ³n cuando no hay ninguna suite seleccionada.
Cambiar una macro requiere recompilar.
Se utiliza `#if`, por lo que el valor `0` desactiva las pruebas.

El programa devuelve `0` si todas las pruebas pasan y `1` si alguna falla,
incluidos los errores de preparaciÃ³n o limpieza. Las comprobaciones siguen
activas en Release. No se necesitan archivos de entrada ni argumentos.

## AÃ±adir una prueba a FileHandling

En `FileHandlingTests.cpp`, aÃ±ade una funciÃ³n que reciba `const fs::path& directory`
y regÃ­strala en la tabla `cases`. Usa `check` para comprobar resultados y
`expectThrows` para comprobar excepciones. Cada caso recibe una carpeta vacÃ­a.
No uses rutas externas a esa carpeta. MantÃ©n los comentarios Doxygen en inglÃ©s.

Las pruebas verifican lectura y escritura de texto, sobrescritura, archivos
vacÃ­os, errores de apertura, directorios vacÃ­os o inexistentes y selecciÃ³n por
extensiÃ³n (incluida la extensiÃ³n vacÃ­a). El filtrado comprueba que no se incluyen
subdirectorios ni archivos anidados. Las listas se ordenan antes de compararlas.
No se simulan fallos de disco, permisos ni enlaces simbÃ³licos.

## AÃ±adir pruebas de otra clase

1. AÃ±ade `OtraClaseTests.h` y `OtraClaseTests.cpp` al proyecto.
2. Declara `int Tests::runOtraClaseTests()`; devuelve `0` si pasa y `1` si falla.
3. Define `OTRA_CLASE_RUN_TESTS` en `RunConfig.h`, con valor `0` o `1`.
4. Incluye su cabecera en `main.cpp` dentro de `#if OTRA_CLASE_RUN_TESTS`.
5. En el main, antes del `if (testsSelected)`, aÃ±ade:

```cpp
#if OTRA_CLASE_RUN_TESTS
    testsSelected = true;
    failures += Tests::runOtraClaseTests();
#endif
```

En el nuevo `.cpp` de pruebas incluye `../RunConfig.h` y protege la
implementaciÃ³n con su propio `#if OTRA_CLASE_RUN_TESTS`, igual que FileHandling.

El main contiene llamadas a suites. Cada suite mantiene sus casos en su propio
archivo. Para ejecutar solo una suite, activa Ãºnicamente su macro. Puedes
activar varias a la vez; el cÃ³digo de salida conserva los fallos de cualquiera.
No aÃ±adas otro main ni incluyas archivos `.cpp` desde otros archivos.

`RunConfig.h` admite tambiÃ©n una definiciÃ³n externa de la macro, gracias a
`#ifndef`; normalmente basta con editar su valor predeterminado.

## TextAnalysisSystem: prueba de integración

Activa `TEXTANALYSISSYSTEM_RUN_TESTS` en `RunConfig.h` (se deja en `1`) y
compila y ejecuta sin argumentos. Resumen esperado: `8 passed, 0 failed`.
Comprueba texto con uno y tres trabajadores, llamadas repetidas, tipos y valores
de los tres analizadores, archivos reales y vacíos, y recuperación tras un archivo
inexistente. El lote comprueba informes, orden de palabras, formato numérico,
filtrado, no recursión, sobrescritura, ausencia de coincidencias, errores de
preparación y continuidad tras un fallo de escritura. Los errores provocados
intencionadamente se muestran en stderr; no significan que el test haya fallado.
Cada caso usa su propia carpeta temporal, eliminada al terminar. No requiere
archivos del usuario. El formateador privado se comprueba mediante batchProcess.


## Carga para profiling de TextAnalysisSystem

`ProfilerTests.cpp` y `ProfilerTests.h` contienen una carga determinista que se
selecciona mediante `PROFILER_RUN_TESTS` en `RunConfig.h`. Se deja activada con
valor `1`; para volver al programa normal, cambia ese valor a `0` y recompila.
Para perfilar solo esta carga, deja las otras suites desactivadas.

Parámetros en `RunConfig.h`:

| Macro | Valor inicial | Significado |
|---|---:|---|
| `PROFILER_TEXT_LINES` | 100000 | Líneas de 15 palabras y 3 frases |
| `PROFILER_ITERATIONS` | 20 | Iteraciones después del calentamiento |
| `PROFILER_THREADS` | 3 | Trabajadores del mismo TextAnalysisSystem |

No requiere argumentos ni archivos. Genera el texto una vez en memoria, con
sentimiento equilibrado y 4096 tokens numerados distintos como máximo.
Reutiliza el sistema para una iteración de calentamiento y después repite
`analyzeText` y `generateReport`, comprobando resultados incluso en Release.
Los resultados de cada iteración se liberan antes de la siguiente; no se acumulan
informes en memoria. Solo se imprimen mensajes de fase y un resumen con duración
y bytes de informe consumidos. Un fallo devuelve 1, y el éxito devuelve 0.

El tiempo mostrado incluye análisis, validación, formato y liberación de resultados
de las iteraciones medidas. Excluye generar el texto, construir el sistema,
calentar y destruir el sistema. Un profiler que capture todo el proceso también
verá esas fases: los mensajes no delimitan automáticamente su captura.
No se mide lectura/escritura de archivos ni `batchProcess`.

Para aumentar la duración, aumenta primero `PROFILER_ITERATIONS`. Para estudiar
el tamaño de entrada, cambia `PROFILER_TEXT_LINES`. Para comparar uno y tres
trabajadores, conserva los otros parámetros y la configuración de compilación.
La duración depende del equipo y de Debug/Release; no hay un umbral de tiempo
que determine si la prueba pasa. Cambiar cualquier macro requiere recompilar.
