// This game's own texts (game.h): the screen effects' switches, the menus' black bars, the guitar's effects (its row
// and the D-pad's switch), the Instruments page's words (a controller's two parts, the keyboard's strum switch) and
// the guitar's and the drums' functions on the Keyboard and Gamepad pages, in
// the launcher's languages (English, German, French, Spanish, Italian). The first run's screens are the launcher's own.
// GH Warriors of Rock's, with Rock Band's words: Overdrive, a kit of four pads and a kick pedal (no cymbals in Rock
// Band 2).

#include "game.h"

#include "settings.h"

namespace launcher::game {

const GameTexts& GameTextsFor(uint32_t language) {
  static const GameTexts kEnglish{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "The glow around lights and bright surfaces.",
          "Depth of field", "The background blurred in some camera shots.",
          "Color looks", "The venues' black and white, sepia, negative and tinted looks.",
          "Film grain", "The grain over the image.",
          "Trails", "Ghost images left behind what moves, in some looks.",
          "Film frame rate", "Some looks update the stage only about 24 times a second.",
          "Black bars in the menus", "With an ultrawide format: the menus at 16:9, black at the sides; songs fill the screen.",
          "Change effects with the D-pad", "Left and right on the D-pad pick the guitar's effect during a song.",
      },
      .toggle_help = {
          "The halo of light around the stage's lights and the brightest surfaces. Off, the image is sharper and flatter.",
          "Blurs the background in some camera shots, as a camera's lens does. Off, everything stays sharp.",
          "The looks the venues switch between during a song: black and white, sepia, photo negative, photocopy, posterized colors, tints and stronger contrast. Off, the scene keeps its own colors; the grey image while the band is failing and Overdrive's look go with them.",
          "A fine grain over the image, as on film or old video.",
          "Some looks leave fading copies of what moves behind it, as an old video camera does. Off, there are no trails.",
          "Some looks show the stage as film does: its picture changes only about 24 times a second while the note highway and the HUD stay smooth. Off, the stage moves at the full frame rate; it is then drawn in every frame, more work for the processor and the graphics card.",
          "With an image format wider than 16:9, the menus, the loading screens and the videos, made for 16:9, are shown with black bars at the sides. From a song's intro the stage fills the whole screen. Off, the menus fill the screen too; their art, made for 16:9, ends before the edges.",
          "During a song, left and right on the D-pad step through the guitar's sound effects: wah, flanger, echo, chorus and none, with any guitar or controller, as a Rock Band guitar's effects switch does. The effect's icon on the track shows which one. The choice stays from song to song; a Rock Band guitar's switch, when moved, takes over again. On the keyboard: Shift + Left and Shift + Right.",
      },
      .choices = {
          "Guitar effect", "The guitar's sound effect in a song.",
      },
      .choice_help = {
          "A Rock Band guitar picks its sound effect with its five-way switch; on other guitars and controllers the game reads no switch, and their effect stays off. Effects switch: as on the console. Wah, Flanger, Echo, Chorus: that effect for every guitar. None: no effect, even with a Rock Band guitar.",
      },
      .choice_values = {{{"Effects switch", "Wah", "Flanger", "Echo", "Chorus", "None"}}},
      .keyboard_tap_title = "Strum when a fret is pressed",
      .keyboard_tap_hint = "Each fret key strums as you press it; frets pressed within 20 ms of each other are one chord, one strum.",
      .part_instrument = "Guitar",
      .part_vocals = "Vocals",
  };
  static const GameTexts kGerman{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Das Leuchten um Lichter und helle Flächen.",
          "Tiefenschärfe", "Der unscharfe Hintergrund in manchen Kameraeinstellungen.",
          "Farblooks", "Die Schwarzweiß-, Sepia-, Negativ- und Farbfilter der Spielorte.",
          "Filmkorn", "Das Korn über dem Bild.",
          "Nachzieheffekt", "Geisterbilder hinter allem, was sich bewegt, in manchen Looks.",
          "Film-Bildrate", "Manche Looks zeigen die Bühne nur etwa 24-mal pro Sekunde neu.",
          "Schwarze Balken in Menüs", "Bei Ultrawide: Menüs in 16:9, schwarz an den Seiten; Songs füllen den Bildschirm.",
          "Effekte mit dem Steuerkreuz wechseln", "Links und rechts auf dem Steuerkreuz wählen im Song den Gitarreneffekt.",
      },
      .toggle_help = {
          "Der Lichtschein um die Bühnenlichter und die hellsten Flächen. Aus ist das Bild schärfer und flacher.",
          "Macht den Hintergrund in manchen Kameraeinstellungen unscharf, wie ein Kameraobjektiv. Aus bleibt alles scharf.",
          "Die Looks, zwischen denen die Spielorte während eines Songs wechseln: Schwarzweiß, Sepia, Fotonegativ, Fotokopie, posterisierte Farben, Tönungen und stärkerer Kontrast. Aus behält die Szene ihre eigenen Farben; das graue Bild, wenn die Band zu scheitern droht, und der Look des Overdrive fallen mit weg.",
          "Ein feines Korn über dem Bild, wie bei Film oder altem Video.",
          "Manche Looks lassen verblassende Kopien hinter allem, was sich bewegt, wie eine alte Videokamera. Aus gibt es keine Spuren.",
          "Manche Looks zeigen die Bühne wie ein Film: Ihr Bild ändert sich nur etwa 24-mal pro Sekunde, während Notenspur und HUD flüssig bleiben. Aus bewegt sich die Bühne mit der vollen Bildrate; sie wird dann in jedem Bild gezeichnet, mehr Arbeit für Prozessor und Grafikkarte.",
          "Bei einem Bildformat breiter als 16:9 erscheinen die Menüs, die Ladebildschirme und die Videos, die für 16:9 gemacht sind, mit schwarzen Balken an den Seiten. Ab dem Intro eines Songs füllt die Bühne den ganzen Bildschirm. Aus füllen auch die Menüs den Bildschirm; ihre für 16:9 gemachte Grafik endet vor den Rändern.",
          "Während eines Songs schalten links und rechts auf dem Steuerkreuz durch die Klangeffekte der Gitarre: Wah, Flanger, Echo, Chorus und keiner, mit jeder Gitarre und jedem Controller, wie der Effektschalter einer Rock-Band-Gitarre. Das Symbol des Effekts auf der Spur zeigt, welcher es ist. Die Wahl bleibt von Song zu Song; wird der Schalter einer Rock-Band-Gitarre bewegt, gilt wieder er. Auf der Tastatur: Umschalt + Links und Umschalt + Rechts.",
      },
      .choices = {
          "Gitarreneffekt", "Der Klangeffekt der Gitarre im Song.",
      },
      .choice_help = {
          "Eine Rock-Band-Gitarre wählt ihren Klangeffekt mit ihrem Fünfwegeschalter; bei anderen Gitarren und Controllern liest das Spiel keinen Schalter, und ihr Effekt bleibt aus. Effektschalter: wie auf der Konsole. Wah, Flanger, Echo, Chorus: dieser Effekt für jede Gitarre. Keiner: kein Effekt, auch nicht mit einer Rock-Band-Gitarre.",
      },
      .choice_values = {{{"Effektschalter", "Wah", "Flanger", "Echo", "Chorus", "Keiner"}}},
      .keyboard_tap_title = "Anschlag beim Drücken eines Bunds",
      .keyboard_tap_hint = "Jede Bundtaste schlägt an, wenn du sie drückst; Bünde, die du innerhalb von 20 ms drückst, sind ein Akkord, ein Anschlag.",
      .part_instrument = "Gitarre",
      .part_vocals = "Gesang",
  };
  static const GameTexts kFrench{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Le halo autour des lumières et des surfaces claires.",
          "Profondeur de champ", "L'arrière-plan flou dans certains plans de caméra.",
          "Looks de couleur", "Les looks noir et blanc, sépia, négatif et teintés des salles.",
          "Grain de film", "Le grain sur l'image.",
          "Traînées", "Des images fantômes derrière ce qui bouge, dans certains looks.",
          "Cadence de film", "Certains looks ne rafraîchissent la scène qu'environ 24 fois par seconde.",
          "Bandes noires dans les menus", "En ultra-large : les menus en 16:9, noir sur les côtés ; les chansons remplissent l'écran.",
          "Changer d'effet avec la croix", "Gauche et droite sur la croix choisissent l'effet de la guitare pendant une chanson.",
      },
      .toggle_help = {
          "Le halo de lumière autour des projecteurs de la scène et des surfaces les plus claires. Désactivé, l'image est plus nette et plus plate.",
          "Rend l'arrière-plan flou dans certains plans, comme l'objectif d'une caméra. Désactivé, tout reste net.",
          "Les looks entre lesquels les salles alternent pendant une chanson : noir et blanc, sépia, négatif photo, photocopie, couleurs postérisées, teintes et contraste renforcé. Désactivé, la scène garde ses propres couleurs ; l'image grise quand le groupe est sur le point d'échouer et le look de l'Overdrive disparaissent avec eux.",
          "Un grain fin sur l'image, comme sur un film ou une vieille vidéo.",
          "Certains looks laissent des copies qui s'estompent derrière ce qui bouge, comme une vieille caméra vidéo. Désactivé, il n'y a pas de traînées.",
          "Certains looks montrent la scène comme un film : son image ne change qu'environ 24 fois par seconde, tandis que la piste de notes et l'interface restent fluides. Désactivé, la scène bouge à la cadence complète ; elle est alors dessinée à chaque image, plus de travail pour le processeur et la carte graphique.",
          "Avec un format d'image plus large que 16:9, les menus, les écrans de chargement et les vidéos, faits pour le 16:9, sont affichés avec des bandes noires sur les côtés. Dès l'intro d'une chanson, la scène remplit tout l'écran. Désactivé, les menus remplissent aussi l'écran ; leurs images, faites pour le 16:9, s'arrêtent avant les bords.",
          "Pendant une chanson, gauche et droite sur la croix directionnelle passent d'un effet sonore de la guitare à l'autre : wah, flanger, écho, chorus et aucun, avec n'importe quelle guitare ou manette, comme le sélecteur d'effets d'une guitare Rock Band. L'icône de l'effet sur la piste indique lequel. Le choix reste d'une chanson à l'autre ; le sélecteur d'une guitare Rock Band, quand on le bouge, reprend la main. Au clavier : Maj + Gauche et Maj + Droite.",
      },
      .choices = {
          "Effet de guitare", "L'effet sonore de la guitare pendant une chanson.",
      },
      .choice_help = {
          "Une guitare Rock Band choisit son effet sonore avec son sélecteur à cinq positions ; sur les autres guitares et manettes, le jeu ne lit aucun sélecteur, et leur effet reste coupé. Sélecteur d'effets : comme sur la console. Wah, Flanger, Écho, Chorus : cet effet pour toutes les guitares. Aucun : pas d'effet, même avec une guitare Rock Band.",
      },
      .choice_values = {{{"Sélecteur d'effets", "Wah", "Flanger", "Écho", "Chorus", "Aucun"}}},
      .keyboard_tap_title = "Gratter en appuyant sur une frette",
      .keyboard_tap_hint = "Chaque touche de frette gratte quand vous l'appuyez ; des frettes appuyées à moins de 20 ms d'écart forment un accord, un seul grattage.",
      .part_instrument = "Guitare",
      .part_vocals = "Chant",
  };
  static const GameTexts kSpanish{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "El resplandor alrededor de las luces y las superficies brillantes.",
          "Profundidad de campo", "El fondo desenfocado en algunas tomas de cámara.",
          "Estilos de color", "Los estilos en blanco y negro, sepia, negativo y con tintes de los escenarios.",
          "Grano de película", "El grano sobre la imagen.",
          "Estelas", "Imágenes fantasma detrás de lo que se mueve, en algunos estilos.",
          "Cuadros de película", "Algunos estilos actualizan el escenario solo unas 24 veces por segundo.",
          "Barras negras en los menús", "En ultrawide: los menús en 16:9, negro a los lados; las canciones llenan la pantalla.",
          "Cambiar efectos con la cruceta", "Izquierda y derecha en la cruceta eligen el efecto de la guitarra durante la canción.",
      },
      .toggle_help = {
          "El halo de luz alrededor de las luces del escenario y de las superficies más brillantes. Desactivado, la imagen es más nítida y más plana.",
          "Desenfoca el fondo en algunas tomas, como lo hace el lente de una cámara. Desactivado, todo queda nítido.",
          "Los estilos entre los que cambian los escenarios durante una canción: blanco y negro, sepia, negativo, fotocopia, colores posterizados, tintes y más contraste. Desactivado, la escena conserva sus propios colores; con ellos se van la imagen gris cuando la banda está por fallar y el estilo del Overdrive.",
          "Un grano fino sobre la imagen, como en una película o un video antiguo.",
          "Algunos estilos dejan copias que se desvanecen detrás de lo que se mueve, como una cámara de video antigua. Desactivado, no hay estelas.",
          "Algunos estilos muestran el escenario como una película: su imagen cambia solo unas 24 veces por segundo mientras la autopista de notas y el HUD siguen fluidos. Desactivado, el escenario se mueve a la tasa de cuadros completa; se dibuja entonces en cada cuadro, más trabajo para el procesador y la tarjeta gráfica.",
          "Con un formato de imagen más ancho que 16:9, los menús, las pantallas de carga y los videos, hechos para 16:9, se muestran con barras negras a los lados. Desde la intro de una canción el escenario llena toda la pantalla. Desactivado, los menús también llenan la pantalla; su arte, hecho para 16:9, termina antes de los bordes.",
          "Durante una canción, izquierda y derecha en la cruceta recorren los efectos de sonido de la guitarra: wah, flanger, eco, chorus y ninguno, con cualquier guitarra o control, como el selector de efectos de una guitarra de Rock Band. El ícono del efecto en la pista muestra cuál es. La elección se mantiene de una canción a otra; el selector de una guitarra de Rock Band, al moverlo, vuelve a mandar. En el teclado: Mayús + Izquierda y Mayús + Derecha.",
      },
      .choices = {
          "Efecto de la guitarra", "El efecto de sonido de la guitarra durante la canción.",
      },
      .choice_help = {
          "Una guitarra de Rock Band elige su efecto de sonido con su selector de cinco posiciones; en otras guitarras y controles el juego no lee ningún selector y su efecto queda apagado. Selector de efectos: como en la consola. Wah, Flanger, Eco, Chorus: ese efecto para todas las guitarras. Ninguno: sin efecto, incluso con una guitarra de Rock Band.",
      },
      .choice_values = {{{"Selector de efectos", "Wah", "Flanger", "Eco", "Chorus", "Ninguno"}}},
      .keyboard_tap_title = "Rasguear al pulsar un traste",
      .keyboard_tap_hint = "Cada tecla de traste rasguea al pulsarla; los trastes pulsados con menos de 20 ms de diferencia son un acorde, un rasgueo.",
      .part_instrument = "Guitarra",
      .part_vocals = "Voz",
  };
  static const GameTexts kItalian{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Il bagliore attorno alle luci e alle superfici chiare.",
          "Profondità di campo", "Lo sfondo sfocato in alcune inquadrature.",
          "Look di colore", "I look in bianco e nero, seppia, negativo e colorati dei locali.",
          "Grana della pellicola", "La grana sull'immagine.",
          "Scie", "Immagini fantasma dietro ciò che si muove, in alcuni look.",
          "Fotogrammi da pellicola", "Alcuni look aggiornano il palco solo circa 24 volte al secondo.",
          "Bande nere nei menu", "In ultrawide: i menu in 16:9, nero ai lati; le canzoni riempiono lo schermo.",
          "Cambia effetto con la croce", "Sinistra e destra sulla croce scelgono l'effetto della chitarra durante la canzone.",
      },
      .toggle_help = {
          "L'alone di luce attorno alle luci del palco e alle superfici più chiare. Disattivato, l'immagine è più nitida e più piatta.",
          "Sfoca lo sfondo in alcune inquadrature, come l'obiettivo di una telecamera. Disattivato, tutto resta nitido.",
          "I look tra cui i locali passano durante una canzone: bianco e nero, seppia, negativo fotografico, fotocopia, colori posterizzati, tinte e contrasto più forte. Disattivato, la scena mantiene i propri colori; l'immagine grigia quando la band sta per fallire e il look dell'Overdrive spariscono con essi.",
          "Una grana fine sull'immagine, come su una pellicola o un vecchio video.",
          "Alcuni look lasciano copie che sfumano dietro ciò che si muove, come una vecchia videocamera. Disattivato, non ci sono scie.",
          "Alcuni look mostrano il palco come una pellicola: la sua immagine cambia solo circa 24 volte al secondo mentre la corsia delle note e l'HUD restano fluidi. Disattivato, il palco si muove al frame rate pieno; viene allora disegnato in ogni fotogramma, più lavoro per il processore e la scheda grafica.",
          "Con un formato d'immagine più largo di 16:9, i menu, le schermate di caricamento e i video, fatti per il 16:9, sono mostrati con bande nere ai lati. Dall'intro di una canzone il palco riempie tutto lo schermo. Disattivato, anche i menu riempiono lo schermo; la loro grafica, fatta per il 16:9, finisce prima dei bordi.",
          "Durante una canzone, sinistra e destra sulla croce direzionale scorrono gli effetti sonori della chitarra: wah, flanger, eco, chorus e nessuno, con qualsiasi chitarra o controller, come il selettore di effetti di una chitarra Rock Band. L'icona dell'effetto sulla corsia mostra quale. La scelta resta da una canzone all'altra; il selettore di una chitarra Rock Band, se spostato, torna a decidere. Sulla tastiera: Maiusc + Sinistra e Maiusc + Destra.",
      },
      .choices = {
          "Effetto della chitarra", "L'effetto sonoro della chitarra durante la canzone.",
      },
      .choice_help = {
          "Una chitarra Rock Band sceglie il suo effetto sonoro con il selettore a cinque posizioni; sulle altre chitarre e controller il gioco non legge nessun selettore e il loro effetto resta spento. Selettore di effetti: come sulla console. Wah, Flanger, Eco, Chorus: quell'effetto per ogni chitarra. Nessuno: nessun effetto, anche con una chitarra Rock Band.",
      },
      .choice_values = {{{"Selettore di effetti", "Wah", "Flanger", "Eco", "Chorus", "Nessuno"}}},
      .keyboard_tap_title = "Plettrata alla pressione di un tasto",
      .keyboard_tap_hint = "Ogni tasto plettra quando lo premi; i tasti premuti entro 20 ms l'uno dall'altro sono un accordo, una plettrata.",
      .part_instrument = "Chitarra",
      .part_vocals = "Voce",
  };
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

namespace {

// The frets' colors (GH Warriors of Rock's) and the chips' text colors.
constexpr uint32_t kGreen = 0x3FAE5F;
constexpr uint32_t kRed = 0xD9443A;
constexpr uint32_t kYellow = 0xE8C547;
constexpr uint32_t kBlue = 0x3E82D6;
constexpr uint32_t kOrange = 0xEB8A35;
constexpr uint32_t kGrey = 0x2A2A30;
constexpr uint32_t kOnFret = 0x0E0E10;
constexpr uint32_t kOnGrey = 0xC9C9D0;
constexpr uint32_t kOnOverdrive = 0x8FD3F5;

// One language's words for the guitar's functions.
struct ControlWords {
  const char* frets;
  const char* strum_group;
  const char* menus;
  const char* green;
  const char* red;
  const char* yellow;
  const char* blue;
  const char* orange;
  const char* strum_up;
  const char* strum_down;
  const char* whammy;
  const char* whammy_chip;
  const char* dpad_up;
  const char* dpad_down;
  const char* right_stick;
};

// The game's guitar (and bass) on the Xbox 360 controller, as a Rock Band guitar sends it (what the game reads from a
// guitar, and from a controller or the keyboard reported as one, src/startup.cpp's gamepad_subtype): the frets on A,
// B, Y, X and LB, strumming on the D-pad, the whammy bar on the right stick, Overdrive on Back.
std::vector<GameControlGroup> Guitar(const ControlWords& w) {
  return {
      {w.frets,
       {
           {int(Bind::kA), "", kGreen, kOnFret, w.green},
           {int(Bind::kB), "", kRed, kOnFret, w.red},
           {int(Bind::kY), "", kYellow, kOnFret, w.yellow},
           {int(Bind::kX), "", kBlue, kOnFret, w.blue},
           {int(Bind::kLeftShoulder), "", kOrange, kOnFret, w.orange},
       }},
      {w.strum_group,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.strum_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.strum_down, w.dpad_down},
           {int(Bind::kRStickRight), w.whammy_chip, kGrey, kOnGrey, w.whammy, w.right_stick},
           {int(Bind::kBack), "OD", kGrey, kOnOverdrive, "Overdrive"},
       }},
      {w.menus,
       {
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

// One language's words for the drums' functions.
struct DrumWords {
  const char* pads;
  const char* kick_group;
  const char* menus;
  const char* red;
  const char* yellow;
  const char* blue;
  const char* green;
  const char* kick;
  const char* kick_chip;
  const char* dpad_up;
  const char* dpad_down;
};

// The game's drums on the Xbox 360 controller, as a Rock Band kit sends them: the pads on B (red), Y (yellow), X
// (blue) and A (green), the kick pedal on LB, Overdrive on Back; the menus on the D-pad and Start. One kit: the same
// list for both lane settings (game.h's kHasFourLaneDrums is off).
std::vector<GameControlGroup> Drums(const DrumWords& w) {
  return {
      {w.pads,
       {
           {int(Bind::kB), "", kRed, kOnFret, w.red},
           {int(Bind::kY), "", kYellow, kOnFret, w.yellow},
           {int(Bind::kX), "", kBlue, kOnFret, w.blue},
           {int(Bind::kA), "", kGreen, kOnFret, w.green},
       }},
      {w.kick_group,
       {
           {int(Bind::kLeftShoulder), w.kick_chip, kGrey, kOnGrey, w.kick},
           {int(Bind::kBack), "OD", kGrey, kOnOverdrive, "Overdrive"},
       }},
      {w.menus,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.dpad_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.dpad_down, w.dpad_down},
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

}  // namespace

const std::vector<GameControlGroup>& GameDrumControlsFor(uint32_t language, bool) {
  static const std::vector<GameControlGroup> kEnglish = Drums({
      "Drums \xC2\xB7 Pads", "Drums \xC2\xB7 Kick and Overdrive", "Menus", "Red pad", "Yellow pad", "Blue pad",
      "Green pad", "Kick pedal", "KICK", "D-pad up", "D-pad down"});
  static const std::vector<GameControlGroup> kGerman = Drums({
      "Schlagzeug \xC2\xB7 Pads", "Schlagzeug \xC2\xB7 Bass und Overdrive", "Menüs", "Rotes Pad", "Gelbes Pad",
      "Blaues Pad", "Grünes Pad", "Bassdrum-Pedal", "BASS", "Steuerkreuz hoch", "Steuerkreuz runter"});
  static const std::vector<GameControlGroup> kFrench = Drums({
      "Batterie \xC2\xB7 Pads", "Batterie \xC2\xB7 Grosse caisse et Overdrive", "Menus", "Pad rouge", "Pad jaune",
      "Pad bleu", "Pad vert", "Pédale de grosse caisse", "GC", "Croix haut", "Croix bas"});
  static const std::vector<GameControlGroup> kSpanish = Drums({
      "Batería \xC2\xB7 Pads", "Batería \xC2\xB7 Bombo y Overdrive", "Menús", "Pad rojo", "Pad amarillo",
      "Pad azul", "Pad verde", "Pedal del bombo", "BOMBO", "Cruceta arriba", "Cruceta abajo"});
  static const std::vector<GameControlGroup> kItalian = Drums({
      "Batteria \xC2\xB7 Pad", "Batteria \xC2\xB7 Cassa e Overdrive", "Menu", "Pad rosso", "Pad giallo", "Pad blu",
      "Pad verde", "Pedale della cassa", "CASSA", "Croce su", "Croce giù"});
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

const std::vector<GameControlGroup>& GameControlsFor(uint32_t language) {
  static const std::vector<GameControlGroup> kEnglish = Guitar({
      "Guitar \xC2\xB7 Frets", "Guitar \xC2\xB7 Strum and effects", "Menus", "Green fret", "Red fret", "Yellow fret",
      "Blue fret", "Orange fret", "Strum up", "Strum down", "Whammy bar", "WHAM", "D-pad up", "D-pad down",
      "Right stick"});
  static const std::vector<GameControlGroup> kGerman = Guitar({
      "Gitarre \xC2\xB7 Bünde", "Gitarre \xC2\xB7 Anschlag und Effekte", "Menüs", "Grüner Bund", "Roter Bund",
      "Gelber Bund", "Blauer Bund", "Oranger Bund", "Anschlag hoch", "Anschlag runter", "Whammy-Hebel", "WHAM",
      "Steuerkreuz hoch", "Steuerkreuz runter", "Rechter Stick"});
  static const std::vector<GameControlGroup> kFrench = Guitar({
      "Guitare \xC2\xB7 Frettes", "Guitare \xC2\xB7 Grattage et effets", "Menus", "Frette verte", "Frette rouge",
      "Frette jaune", "Frette bleue", "Frette orange", "Grattage haut", "Grattage bas", "Levier de vibrato", "VIBR",
      "Croix haut", "Croix bas", "Stick droit"});
  static const std::vector<GameControlGroup> kSpanish = Guitar({
      "Guitarra \xC2\xB7 Trastes", "Guitarra \xC2\xB7 Rasgueo y efectos", "Menús", "Traste verde", "Traste rojo",
      "Traste amarillo", "Traste azul", "Traste naranja", "Rasgueo arriba", "Rasgueo abajo", "Palanca de trémolo",
      "TRÉM", "Cruceta arriba", "Cruceta abajo", "Stick derecho"});
  static const std::vector<GameControlGroup> kItalian = Guitar({
      "Chitarra \xC2\xB7 Tasti", "Chitarra \xC2\xB7 Plettro ed effetti", "Menu", "Tasto verde", "Tasto rosso",
      "Tasto giallo", "Tasto blu", "Tasto arancione", "Plettrata su", "Plettrata giù", "Leva del vibrato", "VIBR",
      "Croce su", "Croce giù", "Levetta destra"});
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

}  // namespace launcher::game
