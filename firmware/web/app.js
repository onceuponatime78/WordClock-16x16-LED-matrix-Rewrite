// SPDX-License-Identifier: GPL-3.0-only
'use strict';

/* ---------------------------------------------------------------- texts */

const TEXTS = {
  de: {
    schedule: 'Zeitplan', scheduleHint: 'Effekte und Farben nach der Uhrzeit', scheduleNote: 'Zu diesen Zeiten stellt sich die Uhr von selbst um, zum Beispiel morgens auf einen ruhigen Effekt und abends auf warmes Licht. Danach kannst du alles weiter von Hand ändern, bis der nächste Eintrag dran ist.', scheduleAdd: 'Eintrag hinzufügen', scheduleDisplay: 'Anzeige', scheduleEffect: 'Effekt', scheduleColor: 'Farbe der Wörter', scheduleKeep: 'Bleibt, wie sie ist', scheduleKeepEffect: 'Bleibt, wie er ist', scheduleOn: 'Einschalten', scheduleOff: 'Ausschalten', scheduleNoEffect: 'Kein Effekt', scheduleNewColor: 'Farbe ändern', scheduleBad: 'Wähle eine Zeit, mindestens einen Tag und mindestens eine Änderung.', scheduleSays: ['Anzeige aus', 'Anzeige an', 'Kein Effekt', 'Effekt {0}', 'neue Farbe'],
    wake: 'Lichtwecker', wakeHint: 'Sonnenaufgang vor dem Aufstehen', wakeNote: 'Vor der Weckzeit wird das Licht hinter den Wörtern langsam heller, von Dunkelrot bis Warmweiß. Es bleibt danach zehn Minuten an, zusammen mit dem Wort für Alarm, falls deine Frontplatte eins hat. Das geht auch bei ausgeschalteter Anzeige.', wakeOn: 'Mit Licht wecken', wakeTime: 'Weckzeit', wakeLight: 'Wird hell in', wakeBri: 'Helligkeit am Ende', wakeStop: 'Für heute beenden', wakeAt: 'Um {0}',
    energy: 'Energie', energyHint: 'Solarleistung, Hausakku und Auto', energyNote: 'Zeigt zwischendurch, wie viel die Sonne liefert und wie voll die Akkus sind. Die Werte schickt dein Smart Home: über MQTT erscheinen in Home Assistant die Felder Solar power, House battery und Car battery, oder über die Adresse unter Smart Home. Ohne neue Werte vergisst die Uhr die alten nach einer Stunde.', energyOn: 'Von selbst zeigen', energyEvery: 'Wie oft', energyNames: ['Solarleistung', 'Hausakku', 'Auto'], energyNone: 'Noch keine Werte', doEnergy: 'Energiewerte setzen',
    signals: 'Signale', signalsHint: 'Bild und Text für Ereignisse im Haus', signalsNote: 'Ein Bild erscheint, danach läuft der Text. Gedacht für Meldungen wie „Waschmaschine fertig“ aus Home Assistant. Mehrere Signale kommen nacheinander.', signalPick: 'Bild', signalText: 'Text, wenn du magst', signalTry: 'Auf der Uhr zeigen', signalUrl: 'Adresse für dieses Signal', signalMqtt: 'Oder als Text an das Feld „Signal“ in Home Assistant',
    signalNames: 'Waschmaschine|Klingel|Fenster|Tür|Post|Telefon|Auto|Akku|Sonne|Regenschirm|Wasser|Feuer|Warnung|Müll|Kaffee|Erledigt|Stern|Torte|Herz|Osterei|Kürbis|Tannenbaum|Mond',
    pictures: 'Eigene Bilder', picturesHint: 'Malen, Fotos und kleine Filme', picturesNote: 'Male mit dem Finger oder der Maus, oder lade ein Bild oder GIF hoch. Während das Bild auf der Uhr zu sehen ist, malst du dort mit. Es wird von selbst gespeichert.', pictureNumber: 'Bild {0}', pictureCanvas: 'Malfläche mit 16 mal 16 Punkten. Pfeiltasten bewegen den Stift, die Leertaste malt.', pictureShow: 'Auf der Uhr zeigen', pictureEnd: 'Uhrzeit zeigen', pictureClear: 'Leeren', pictureClearAsk: 'Dieses Bild löschen?', pictureEmpty: 'Male zuerst etwas.', pictureLoad: 'Bilder oder GIF hochladen', pictureLoadNote: 'Dein Browser rechnet alles auf 16 × 16 Punkte um. Am besten wirken Motive mit wenigen, großen Formen. Mehrere Bilder oder ein animiertes GIF werden zu einem Film mit höchstens 42 Bildern.', pictureReplace: 'Das jetzige Bild ersetzen?', pictureReplaceYes: 'Ersetzen', pictureBad: 'Dieses Bild kann der Browser nicht öffnen.', pictureBlank: 'Von diesem Bild bleibt nichts übrig.', pictureWhole: 'Ganzes Bild', pictureWholeHint: 'Sonst wird die Mitte quadratisch ausgeschnitten', pictureNoBack: 'Hintergrund weglassen', pictureNoBackHint: 'Die einfarbige Fläche am Rand bleibt dunkel', plainColors: 'Nur Grundfarben', plainColorsHint: 'Klarer bei Logos und Symbolen', ownColor: 'Eigene Farbe', filmPictures: 'Bilder des Films', filmPicture: 'Bild {0} von {1}', filmAdd: 'Bild anfügen', filmRemove: 'Dieses Bild entfernen', filmTime: 'Zeit pro Bild', filmFull: 'Mehr als 42 Bilder passen nicht.', filmThinned: 'Das GIF hat {0} Bilder. 42 davon sind geblieben, das Tempo stimmt weiterhin.', filmFailed: 'Das Bild konnte nicht gespeichert werden.', pictureLong: 'So lange', lengths: [[10, '10 Sekunden'], [60, '1 Minute'], [600, '10 Minuten'], [3600, '1 Stunde']], eraser: 'Radierer', paintNames: 'Radierer|Weiß|Grau|Rot|Orange|Gelb|Hellgrün|Grün|Türkis|Hellblau|Blau|Violett|Rosa|Braun|Dunkelgrau|Haut',
    quiz: 'Wörterrätsel', quizHint: 'Buchstaben auf der Uhr, das Wort rätst du hier', quizNote: 'Die Uhr zeigt alle Buchstaben eines Wortes, aber durcheinander. Welches Wort ist es?', quizNew: 'Neues Wort', quizGuess: 'Dein Tipp', quizCheck: 'Prüfen', quizHelp: 'Tipp geben', quizGive: 'Auflösen', quizRight: 'Richtig! Es war {0}.', quizWrong: 'Leider nicht. Versuch es noch einmal.', quizWas: 'Es war {0}.', quizStart: 'beginnt mit {0}', quizLength: '{0} Buchstaben', quizScore: 'Gelöst: {0}',
    quizWords: 'APFEL AUGE BANANE BAUM BIRNE BLUME BRILLE BROT BUCH DACH ELEFANT ENTE ESEL FEDER FENSTER FEUER FISCH FLASCHE GABEL GARTEN GELD GITARRE HAMMER HAND HASE HAUS HERBST HIMMEL HUND IGEL INSEL KATZE KERZE KIRSCHE KUCHEN LAMPE LEITER LICHT LINEAL MAUS MESSER MOND NASE NEBEL OMA PFERD PILZ REGEN REISE RING ROSE SCHIFF SCHNEE SCHULE SEIFE SOMMER SONNE SPIEGEL STERN STUHL TASSE TIGER TISCH TOMATE UHR VOGEL WAGEN WALD WASSER WINTER WOLKE ZEBRA ZITRONE ZUCKER ZUG ZWIEBEL',
    oracle: 'Orakel', oracleHint: 'Ja, nein oder vielleicht', oracleNote: 'Stell eine Frage, die man mit Ja oder Nein beantworten kann. Deine Frage bleibt auf diesem Gerät, die Antwort kommt auf der Uhr.', oracleQuestion: 'Deine Frage', oracleAsk: 'Orakel befragen', oracleLook: 'Schau auf die Uhr …',
    moon: 'Mond', moonNote: 'Zweimal in der Stunde der echte Mond, nur nachts', festive: 'Festtage', festiveNote: 'Tannenbaum im Advent und Schnee an Weihnachten, Herz am Valentinstag, Osterei, Kürbis an Halloween', festiveTry: ['Tannenbaum', 'Herz', 'Osterei', 'Kürbis'],
    rainWarn: 'Vor Regen warnen', rainNote: 'Ein Regenschirm, eine Stunde lang alle fünf Minuten, wenn es in den nächsten zwölf Stunden wahrscheinlich regnet', rainTime: 'Ab',
    scores: 'Bestenliste', scoreNew: 'Du bist in der Bestenliste!', scoreName: 'Deine Initialen', scoreReset: 'Bestenliste löschen', scoreAsk: 'Alle Ergebnisse löschen?',
    fun: 'Spaß', funHint: 'Spiele, Bilder, Rätsel, Orakel, Geist und Haustier', tryIt: 'Vorführen: {0}', funOff: 'Schalte zuerst die Anzeige ein.',
    ghost: 'Geisterstunde', ghostNote: 'Um Mitternacht, an Halloween den ganzen Abend zu jeder Stunde', pacman: 'Pac-Man', pacmanNote: 'Frisst zu jeder vollen Stunde die alte Zeit, nicht nachts',
    pet: 'Haustier', petNote: 'Kommt zweimal in der Stunde vorbei. Friert bei Frost, schwitzt bei Hitze und schmollt, wenn drei Tage niemand diese Seite öffnet', tipsy: 'Angetrunken', tipsyNote: 'In den Nächten auf Samstag und Sonntag bis 5 Uhr torkeln die Wörter, wenn sich die Zeit ändert',
    newYear: 'Silvester', newYearNote: 'Zählt die letzte Minute des Jahres herunter, dann Feuerwerk', skyFx: 'Echtes Wetter', skyNote: 'Regen, Schnee und Gewitter hinter den Wörtern, wenn es draußen so ist. Nieselregen zählt nicht. Nachts nur, wenn „Auch nachts“ bei der Animation an ist', skyPlace: 'Dafür braucht die Uhr deinen Ort.', skyTry: ['Regen', 'Schnee', 'Gewitter'],
    spell: 'Geheime Botschaft', spellHint: 'Die Uhr buchstabiert mit ihren eigenen Buchstaben', spellNote: 'Die Buchstaben leuchten nacheinander auf der Frontplatte auf. Wer zusieht, muss mitlesen.', spellMissing: 'Diese Zeichen fehlen auf der Frontplatte und werden ausgelassen: {0}',
    games: 'Spiele', gamesHint: 'Snake, Tetris und Pong, gesteuert vom Telefon', gamesNote: 'Gespielt wird auf der Uhr, gesteuert hier oder mit den Pfeiltasten. Nach einer Minute ohne Taste kommt die Uhrzeit zurück.', pongNote: 'Zu zweit öffnet jeder diese Seite auf seinem Telefon und wählt eine Seite. Fehlt jemand, spielt die Uhr.', sides: ['Links', 'Rechts'], stopGame: 'Beenden', points: 'Punkte: {0}', keys: { left: 'Links', right: 'Rechts', up: 'Hoch', down: 'Runter', turn: 'Drehen', drop: 'Fallen lassen' },
    moody: 'Kommentare', moodyHint: 'Was die Uhr von sich aus sagt', moodyOn: 'Kommentare einschalten', moodyNote: 'Zur eingestellten Zeit läuft der Text über die Uhr. Mehrere Texte, getrennt durch „ / “, wechseln sich zufällig ab.', moodyAdd: 'Kommentar hinzufügen', moodyText: 'Text', moodyTime: 'Uhrzeit', moodyDays: 'Tage', moodyBad: 'Text, Uhrzeit und mindestens ein Tag fehlen noch.', moodyFill: 'Beispiele eintragen', everyDay: 'Jeden Tag',
    moodySamples: '1,420,SCHON WIEDER MONTAG? / NUR NOCH FÜNF TAGE\n16,960,FEIERABEND! / WOCHENENDE!\n31,60,AB INS BETT / WEISST DU, WIE SPÄT ES IST?\n127,750,HUNGER? / MAHLZEIT!',
    on: 'An', off: 'Aus', power: 'Anzeige', animation: 'Animation', show: 'Show', digital: 'Ziffern', brightness: 'Helligkeit', extraWords: 'Zusatzwörter',
    day: 'Tag', night: 'Nacht', back: 'Zurück', displayOff: 'Anzeige aus', noTime: 'Noch keine Uhrzeit',
    limited: 'Von außen auf {0} begrenzt', unlimit: 'Aufheben',
    colors: 'Farben', colorsHint: 'Wörter und Hintergrund, Tag und Nacht', animationHint: 'Bewegte Lichter hinter den Wörtern', words: 'Wörter', wordsHint: 'Zusatzwörter und ihre Farben',
    wordsOn: '{0} eingeschaltet', noWords: 'Keins eingeschaltet', text: 'Lauftext', textHint: 'Eine Nachricht über die Uhr schicken',
    smart: 'Smart Home', smartHint: 'Adressen zum Kopieren', settings: 'Einstellungen', settingsHint: 'Frontplatte, Zeit, WLAN, Passwort',
    wordColor: 'Farbe der Wörter', background: 'Hintergrund', wordBri: 'Helligkeit der Wörter', backBri: 'Helligkeit des Hintergrunds', random: 'Jede Minute eine neue Farbe', randomNote: 'Nur am Tag',
    nightMode: 'Nachts eigene Farben und Helligkeit', dayStart: 'Der Tag beginnt um', dayEnd: 'Die Nacht beginnt um', colorValue: 'Eigene Farbe',
    fxOn: 'Animation hinter den Wörtern', effect: 'Effekt', running: 'Gerade läuft {0}', skies: { rain: 'Regen', snow: 'Schnee', storm: 'Gewitter', sunrise: 'Sonnenaufgang' }, search: 'Effekt suchen', noEffect: 'Kein Effekt gefunden', palette: 'Farbpalette', speed: 'Tempo', intensity: 'Stärke', custom: 'Regler {0}', option: 'Option {0}',
    fxColor: ['Farbe', 'Hintergrund', 'Dritte Farbe'], fxBri: 'Helligkeit der Animation', fxEdge: 'Dunkler Rand um die Wörter', fxNight: 'Auch nachts', fxChange: 'Effekt wechseln', never: 'nie', minutes: '{0} min', adjust: 'Anpassen', behaviour: 'Verhalten',
    showTitle: 'Show', showNote: 'Die Animation für kurze Zeit ohne Wörter.', showLength: 'Dauer', seconds: '{0} s', fxHourly: 'Zu jeder vollen Stunde', notNight: 'Nicht nachts', showNow: 'Show starten', matrix: 'Fläche',
    favorite: 'Favorit', allEffects: 'Alle', favorites: 'Favoriten', noFavorites: 'Noch keine Favoriten. Tippe auf den Stern neben einem Effekt.', favoritesNote: 'Der automatische Wechsel nimmt nur deine Favoriten.', anyNote: 'Der automatische Wechsel nimmt alle Effekte für Flächen. Mit Favoriten wählst du selbst aus.',
    timer: 'Küchentimer', timerHint: 'Countdown in Ziffern oder als Sanduhr', timerNote: 'Die Uhr zählt herunter. Am Ende blinkt sie eine Minute lang mit der Animation.', sandglass: 'Als Sanduhr', sandglassHint: 'Der Sand rieselt über die ganze Uhr, die letzten zehn Sekunden zählen in Ziffern', timerMinutes: 'Andere Dauer', timerStart: 'Starten', timerStop: 'Stoppen', timerDone: 'Fertig!', timerLeft: 'Noch {0}',
    mqtt: 'MQTT', mqttNote: 'Verbindet die Uhr mit einem MQTT-Broker. Home Assistant findet sie dann von selbst, mit Anzeige, Helligkeit, Farbe, Effekten, Zusatzwörtern, Lauftext und Timer.', mqttOn: 'Mit MQTT verbinden', mqttHost: 'Adresse des Brokers', mqttHostHint: 'Bei Home Assistant meist die Adresse von Home Assistant selbst', mqttPort: 'Port', mqttUser: 'Benutzer', mqttPassword: 'Passwort', mqttKeep: 'Gesetzt. Zum Ändern neu eingeben', mqttNoHost: 'Trage zuerst die Adresse des Brokers ein.', mqttPlain: 'Die Verbindung ist nicht verschlüsselt. Lege für die Uhr am besten einen eigenen Benutzer an.',
    mqttStates: { off: 'Nicht verbunden', connecting: 'Verbindung wird aufgebaut', connected: 'Verbunden', password: 'Der Broker lehnt Benutzer oder Passwort ab', unreachable: 'Der Broker ist nicht erreichbar', paused: 'Angehalten, weil die Uhr dabei mehrmals abgestürzt ist. Zum erneuten Versuch aus- und wieder einschalten' },
    backup: 'Sicherung', backupNote: 'Speichert alle Einstellungen in einer Datei, auch den Kalender. WLAN und Passwörter sind nicht enthalten.', backupSave: 'Datei speichern', backupLoad: 'Datei laden', backupAsk: 'Die Einstellungen aus „{0}“ übernehmen? Die jetzigen werden überschrieben.', backupBad: 'Das ist keine Sicherung dieser Uhr.', backupDone: 'Einstellungen übernommen',
    memoryLow: 'davon nie unter', crash: 'Absturzbericht herunterladen', crashNote: 'Die Uhr ist einmal abgestürzt und hat einen Bericht gespeichert. Er kann Passwörter enthalten, gib ihn also nicht öffentlich weiter.',
    weather: 'Außentemperatur', weatherHint: 'Aus dem Internet, für deinen Ort', weatherNote: 'Die Uhr zeigt zwischendurch die Temperatur draußen. Sie fragt dafür alle 15 Minuten Open-Meteo und schickt nur den Ort, auf etwa einen Kilometer gerundet und unverschlüsselt.', weatherOn: 'Außentemperatur abrufen', weatherEvery: 'Von selbst zeigen', everyMinutes: ['Alle {0} Minuten', 'Jede Minute', 'Nur auf Knopfdruck', 'Jede Stunde'], weatherShow: 'Dauer', weatherColor: 'Farbe je nach Temperatur', weatherColorNote: 'Von Blau bei Frost bis Rot bei Hitze', weatherNow: 'Jetzt zeigen',
    weatherStates: { waiting: 'Die Temperatur wird abgerufen', failed: 'Open-Meteo ist gerade nicht erreichbar. Die Uhr versucht es weiter.' }, weatherIs: 'Draußen sind es {0}', weatherNoPlace: 'Suche zuerst deinen Ort.', weatherSource: 'Wetterdaten von', doTemperature: 'Außentemperatur zeigen',
    placeSearch: 'Ort suchen', placeFind: 'Suchen', placeNone: 'Kein Ort gefunden', placeOffline: 'Die Suche ist nicht erreichbar. Du kannst Breite und Länge selbst eintragen.', placeSet: 'Eingestellt: {0}',
    byTime: 'Feste Zeiten', bySun: 'Sonnenstand', place: 'Oder Breite und Länge', placeHint: 'Zum Beispiel 52.52, 13.40. In Google Maps: langer Druck auf den Ort', placeBad: 'Bitte so eingeben: 52.52, 13.40', sunDelay: 'Nacht beginnt nach Sonnenuntergang', sunToday: 'Heute ist von {0} bis {1} Tag.', sunAlways: 'Heute bleibt es durchgehend Tag.', sunNever: 'Heute bleibt es durchgehend Nacht.', sunNoPlace: 'Ohne Standort gelten die festen Zeiten.', doTimer: 'Küchentimer in Minuten', doTimerOff: 'Küchentimer stoppen',
    calendar: 'Kalender', calendarHint: 'Müllabfuhr, Geburtstage und andere Termine', calendarNote: 'An diesen Tagen leuchtet ein Zusatzwort von selbst. Tippe auf der Startseite auf das Wort, wenn es erledigt ist.', entries: ['{0} Termin', '{0} Termine'],
    trash: 'Müllabfuhr', birthday: 'Geburtstag', otherDate: 'Anderer Termin', word: 'Wort', repeat: 'Wiederholung', repeats: { 0: 'Einmal', 1: 'Jede Woche', 2: 'Alle 2 Wochen', 3: 'Alle 3 Wochen', 4: 'Alle 4 Wochen', 12: 'Jedes Jahr' },
    weekday: 'Wochentag', nextDate: 'Nächster Termin', date: 'Datum', lightFrom: 'Leuchtet ab', dayBefore: 'Am Tag davor', sameDay: 'Am selben Tag', lightUntil: 'Bis, am Tag selbst', binColor: 'Farbe, zum Beispiel die der Tonne', remove: 'Löschen', add: 'Hinzufügen', edit: 'Bearbeiten',
    badTimes: 'Das Ende muss nach dem Anfang liegen.', badDate: 'Bitte wähle ein Datum.', full: 'Mehr Termine passen nicht in die Uhr.', notOnPlate: 'Dieses Wort gibt es auf deiner Frontplatte nicht.', next: 'nächster Termin {0}', past: 'vorbei', done: '{0} ist erledigt', reminded: 'Erinnerung',
    wordsNote: 'Diese Wörter leuchten zusätzlich zur Uhrzeit.', own: 'Eigene Laufschriften', ownNote: 'Freie Plätze: {0} von {1}. Eingeschaltet läuft ein Text sofort über die Uhr und dann immer wieder. Mehrere wechseln sich ab.', ownAdd: 'Text hinzufügen', ownFull: 'Dafür ist auf der Uhr kein Platz mehr. Kürze oder lösche einen Text.', ownText: 'Text', ownEvery: 'Abstand', textSpeed: 'Tempo der Laufschrift', textSpeeds: ['sehr langsam', 'langsam', 'mittel', 'schnell', 'sehr schnell'], singleWord: 'Auf dieser Frontplatte leuchtet immer nur ein Spruch. Der nächste löst ihn ab, ein Termin im Kalender geht vor.', boss: 'Boss oder Lady', bossNote: 'Wer in den Sprüchen gemeint ist', message: 'Nachricht', send: 'Über die Uhr schicken', sent: 'Läuft über die Uhr', textColor: 'Farbe', offNote: 'Die Anzeige ist ausgeschaltet.',
    smartNote: 'Jede Adresse ist ein einfacher Aufruf, zum Beispiel für Home Assistant, Shelly oder einen Kurzbefehl.', copy: 'Kopieren', copied: 'Kopiert', token: 'Schlüssel erneuern', tokenNote: 'Die Adressen enthalten einen geheimen Schlüssel, weil ein Passwort gesetzt ist. Nach dem Erneuern gelten die alten Adressen nicht mehr.', tokenDone: 'Neuer Schlüssel gilt',
    doOn: 'Anzeige ein', doOff: 'Anzeige aus', doBri: 'Helligkeit in Prozent begrenzen', doBriAuto: 'Begrenzung aufheben', doColor: 'Farbe der Wörter und des Hintergrunds', doWord: 'Zusatzwort einschalten', doWordOff: 'Zusatzwort ausschalten', doText: 'Lauftext', doEffect: 'Animation starten', doEffectOff: 'Animation beenden', doShow: 'Show in Sekunden', doTime: 'Uhrzeit in Ziffern', doStatus: 'Zustand als JSON', sampleText: 'Essen ist fertig',
    ledPin: 'Datenpin der LED-Matrix', ledPinNote: 'Nur ändern, wenn die Matrix an einem anderen Pin angeschlossen ist. Üblich ist GPIO 32.', ledPinAsk: 'Daten an GPIO {0} senden? Ist die Matrix dort nicht angeschlossen, bleibt sie dunkel. Diese Seite geht weiter, du kannst den Pin hier wieder zurückstellen.', ledPinYes: 'Umstellen',
    plate: 'Frontplatte', transition: 'Wenn sich die Zeit ändert', transitions: ['Sofort umschalten', 'Weich überblenden', 'Fallende Buchstaben', 'Auflösen', 'Tippen'], singleMinutes: 'Einzelne Minuten anzeigen', singleNote: 'In der letzten Zeile, zum Beispiel „+ 2 Minuten“', digitalOn: 'Zu jeder halben Stunde große Ziffern', digitalNote: 'Für 15 Sekunden', showIp: 'Nach dem Einschalten die Adresse zeigen',
    time: 'Zeit', zone: 'Zeitzone', otherZone: 'Andere …', zoneText: 'Zeitzone in POSIX-Schreibweise', ntp: 'Zeitserver', page: 'Diese Seite', theme: 'Darstellung', auto: 'Automatisch', dark: 'Dunkel', light: 'Hell', language: 'Sprache',
    wifi: 'WLAN', security: 'Passwort', firmware: 'Firmware', about: 'Über diese Uhr', notSet: 'Nicht gesetzt', isSet: 'Gesetzt', device: 'Gerät', restart: 'Neu starten', restartAsk: 'Die Uhr neu starten?', restarting: 'Die Uhr startet neu', reset: 'Alles zurücksetzen', resetAsk: 'Alle Einstellungen löschen, auch WLAN und Passwort? Die Uhr öffnet danach das WLAN „WordClock“.', cancel: 'Abbrechen',
    welcome: 'Willkommen', welcomeNote: 'Verbinde die Uhr mit deinem WLAN, dann stellt sie sich von selbst.', online: 'Verbunden mit {0}', connecting: 'Verbindung wird aufgebaut', setup: 'Nicht verbunden', isOffline: 'Ohne Router', address: 'Adresse', signal: 'Empfang', networks: 'Netze in der Nähe', scan: 'Erneut suchen', scanning: 'Suche läuft …', noNetworks: 'Noch kein Netz gefunden', otherNet: 'Anderes Netz', ssid: 'Name des WLANs', wifiPassword: 'WLAN-Passwort', open: 'offen', connect: 'Verbinden',
    trying: 'Die Uhr meldet sich im WLAN an. Das dauert bis zu 25 Sekunden.', connected: 'Geschafft. Die Uhr ist jetzt im WLAN „{0}“ und hat die Adresse {1}. Verbinde auch dein Telefon wieder mit diesem WLAN.', openClock: 'Uhr öffnen', wrongPassword: 'Das Passwort passt nicht zu diesem WLAN. Bitte prüfe es und versuche es noch einmal.', notfound: 'Dieses WLAN ist nicht erreichbar. Die Uhr kann nur 2,4 GHz empfangen.', failed: 'Die Verbindung ist nicht zustande gekommen. Bitte versuche es noch einmal.',
    offlineTitle: 'Ohne Router', offlineNote: 'Die Uhr öffnet ihr eigenes WLAN „WordClock“. Die Zeit übernimmt sie von dem Gerät, das diese Seite öffnet.', offlineOn: 'Eigenes WLAN verwenden', offlinePassword: 'Passwort für das eigene WLAN', optional: 'Leer lassen für ein offenes WLAN, sonst 8 bis 63 Zeichen', offlineAsk: 'Die Uhr verlässt jetzt dein WLAN. Verbinde dich danach mit dem WLAN „WordClock“ und öffne http://192.168.4.1.', offlineStart: 'Umstellen', offlineEnd: 'Wieder mit dem Router verbinden', timeSet: 'Uhrzeit von diesem Gerät übernehmen', timeDone: 'Uhrzeit übernommen',
    securityNote: 'Schützt diese Seite. Ohne Passwort kann jeder im WLAN die Uhr einstellen. Das Passwort wird ohne Verschlüsselung übertragen, nimm also eins, das du sonst nicht benutzt.', oldPassword: 'Bisheriges Passwort', newPassword: 'Neues Passwort', passwordLength: '8 bis 64 Zeichen', save: 'Speichern', removePassword: 'Passwort entfernen', logout: 'Abmelden', saved: 'Gespeichert', forgotten: 'Vergessen? Halte die BOOT-Taste an der Platine 10 Sekunden gedrückt, bis die Uhr grün leuchtet.', login: 'Anmelden', password: 'Passwort', badPassword: 'Das Passwort stimmt nicht.', wait: 'Zu viele Versuche. Bitte warte einen Moment.',
    firmwareNote: 'Oder wähle selbst eine Datei, zum Beispiel wordclock-…-update.bin. Die Uhr prüft sie und behält die alte Firmware, wenn etwas nicht stimmt.', updateNote: 'Die Uhr fragt bei GitHub nach der neuesten Version, wenn du diese Seite öffnest. Installiert wird nur, wenn du es auslöst oder das automatische Update einschaltest.', updateAuto: 'Updates selbst installieren', updateAutoHint: 'Nachts zwischen 3 und 5 Uhr. Die Uhr startet dabei neu. Sie sucht dafür jeden Tag nach neuen Versionen.', updateSearch: 'Suche nach einer neuen Version …', updateNone: 'Du hast die neueste Version.', updateNew: 'Version {0} ist da', updateFailed: 'Die Uhr kann GitHub nicht erreichen. Hat sie Internet?', updateAgain: 'Erneut suchen', updateBroken: 'Das hat nicht geklappt. Die alte Firmware läuft weiter.', updateDaily: 'Jeden Tag nach neuen Versionen suchen', updateDailyHint: 'Auch für Home Assistant: dort kannst du das Update dann starten', updateInstall: 'Jetzt installieren', updateNews: 'Was ist neu? (Englisch)', updateLoad: 'Version {0} wird geladen und geprüft: {1} %', updateRestart: 'Fertig. Die Uhr startet neu, dann lädt diese Seite von selbst neu. Lass die Uhr noch eine halbe Minute am Strom.', firmwareLocked: 'Setze zuerst ein Passwort. Ohne Passwort könnte jeder im WLAN eine fremde Firmware einspielen.', setPassword: 'Passwort setzen', chooseFile: 'Datei', upload: 'Hochladen', uploading: 'Wird übertragen: {0} %', uploadDone: 'Fertig. Die Uhr startet mit der neuen Firmware.', uploadFailed: 'Die Datei wurde nicht angenommen ({0}). Die alte Firmware läuft weiter.', version: 'Version', uptime: 'Läuft seit', memory: 'Freier Speicher', hours: '{0} h {1} min',
    originTitle: 'Herkunft', origin: 'Die WordClock 16×16 ist ein Projekt von AWSW: Gehäuse, Frontplatten und der ursprüngliche Programmcode von 2023 stammen von dort. Diese Firmware baut auf diesem Code auf und ist unabhängig entstanden.', licenceTitle: 'Lizenz', licence: 'Freie Software unter der GNU General Public License Version 3, ohne jede Gewährleistung.', parts: 'Verwendete Software',
    lost: 'Keine Verbindung zur Uhr. Neuer Versuch läuft …', refused: 'Die Uhr hat das nicht angenommen: {0}', loading: 'Wird geladen …',
  },
  en: {
    schedule: 'Schedule', scheduleHint: 'Effects and colours by the time of day', scheduleNote: 'At these times the clock changes by itself, for example to a calm effect in the morning and to warm light in the evening. After that you can still change everything by hand, until it is the turn of the next entry.', scheduleAdd: 'Add an entry', scheduleDisplay: 'Display', scheduleEffect: 'Effect', scheduleColor: 'Colour of the words', scheduleKeep: 'Stays as it is', scheduleKeepEffect: 'Stays as it is', scheduleOn: 'Switch on', scheduleOff: 'Switch off', scheduleNoEffect: 'No effect', scheduleNewColor: 'Change the colour', scheduleBad: 'Choose a time, at least one day and at least one change.', scheduleSays: ['Display off', 'Display on', 'No effect', 'Effect {0}', 'new colour'],
    wake: 'Wake-up light', wakeHint: 'A sunrise before you get up', wakeNote: 'Before the wake-up time the light behind the words slowly grows, from deep red to warm white. It stays on for ten minutes afterwards, together with the word for alarm if your front plate has one. This also works with the display switched off.', wakeOn: 'Wake me with light', wakeTime: 'Wake-up time', wakeLight: 'Gets bright within', wakeBri: 'Brightness at the end', wakeStop: 'End it for today', wakeAt: 'At {0}',
    energy: 'Energy', energyHint: 'Solar power, house battery and car', energyNote: 'Shows now and then how much the sun delivers and how full the batteries are. Your smart home sends the values: with MQTT, Home Assistant gets the fields Solar power, House battery and Car battery, or use the address under Smart home. Without new values the clock forgets the old ones after an hour.', energyOn: 'Show by itself', energyEvery: 'How often', energyNames: ['Solar power', 'House battery', 'Car'], energyNone: 'No values yet', doEnergy: 'Set the energy values',
    signals: 'Signals', signalsHint: 'Picture and text for events at home', signalsNote: 'A picture appears, then the text scrolls. Made for messages such as “washing machine done” from Home Assistant. Several signals come one after the other.', signalPick: 'Picture', signalText: 'Text, if you like', signalTry: 'Show on the clock', signalUrl: 'Address for this signal', signalMqtt: 'Or as text for the field “Signal” in Home Assistant',
    signalNames: 'Washing machine|Doorbell|Window|Door|Mail|Phone|Car|Battery|Sun|Umbrella|Water|Fire|Warning|Trash|Coffee|Done|Star|Cake|Heart|Easter egg|Pumpkin|Christmas tree|Moon',
    pictures: 'Your pictures', picturesHint: 'Drawings, photos and little films', picturesNote: 'Draw with a finger or the mouse, or upload an image or GIF. While the picture is on the clock, your strokes appear there. It is saved by itself.', pictureNumber: 'Picture {0}', pictureCanvas: 'Canvas with 16 by 16 dots. The arrow keys move the pen, the space bar draws.', pictureShow: 'Show on the clock', pictureEnd: 'Show the time', pictureClear: 'Clear', pictureClearAsk: 'Delete this picture?', pictureEmpty: 'Draw something first.', pictureLoad: 'Upload images or a GIF', pictureLoadNote: 'Your browser turns everything into 16 × 16 dots. Subjects with few, large shapes look best. Several images or an animated GIF become a film of up to 42 pictures.', pictureReplace: 'Replace the present picture?', pictureReplaceYes: 'Replace', pictureBad: 'The browser cannot open this image.', pictureBlank: 'Nothing is left of this image.', pictureWhole: 'Whole image', pictureWholeHint: 'Otherwise the middle is cut out as a square', pictureNoBack: 'Leave out the background', pictureNoBackHint: 'The plain area at the edge stays dark', plainColors: 'Basic colours only', plainColorsHint: 'Clearer for logos and symbols', ownColor: 'Your own colour', filmPictures: 'Pictures of the film', filmPicture: 'Picture {0} of {1}', filmAdd: 'Add a picture', filmRemove: 'Remove this picture', filmTime: 'Time per picture', filmFull: 'There is no room for more than 42 pictures.', filmThinned: 'The GIF has {0} pictures. 42 of them are left, the speed is the same.', filmFailed: 'The picture could not be saved.', pictureLong: 'For', lengths: [[10, '10 seconds'], [60, '1 minute'], [600, '10 minutes'], [3600, '1 hour']], eraser: 'Eraser', paintNames: 'Eraser|White|Grey|Red|Orange|Yellow|Light green|Green|Turquoise|Light blue|Blue|Purple|Pink|Brown|Dark grey|Skin',
    quiz: 'Word quiz', quizHint: 'Letters on the clock, guess the word here', quizNote: 'The clock shows all letters of a word, but scrambled. Which word is it?', quizNew: 'New word', quizGuess: 'Your guess', quizCheck: 'Check', quizHelp: 'Give me a hint', quizGive: 'Solve it', quizRight: 'Right! It was {0}.', quizWrong: 'Not quite. Try again.', quizWas: 'It was {0}.', quizStart: 'starts with {0}', quizLength: '{0} letters', quizScore: 'Solved: {0}',
    quizWords: 'APPLE AUTUMN BANANA BEACH BIRD BOTTLE BREAD BRIDGE BUTTER CANDLE CASTLE CHAIR CHERRY CIRCLE CLOUD COFFEE DRAGON EAGLE ELEPHANT FEATHER FINGER FIRE FLOWER FOREST GARDEN GHOST GIRAFFE GUITAR HAMMER HONEY HORSE HOUSE ISLAND KITCHEN LADDER LEMON LETTER LION MIRROR MONKEY MOON MOUNTAIN MOUSE NEEDLE OCEAN ORANGE PENCIL PEPPER PIRATE PLANET POCKET RABBIT RAINBOW RIVER ROBOT ROCKET SCHOOL SILVER SNOW SPIDER SPOON SPRING STAR STREET SUGAR SUMMER TABLE TIGER TOMATO TRAIN TURTLE UMBRELLA VIOLIN WATER WINDOW WINTER',
    oracle: 'Magic ball', oracleHint: 'Yes, no or maybe', oracleNote: 'Ask a question that can be answered with yes or no. Your question stays on this device, the answer comes on the clock.', oracleQuestion: 'Your question', oracleAsk: 'Ask the magic ball', oracleLook: 'Look at the clock …',
    moon: 'Moon', moonNote: 'The real moon twice an hour, only at night', festive: 'Holidays', festiveNote: 'A tree in Advent and snow at Christmas, a heart on Valentine’s Day, an Easter egg, a pumpkin at Halloween', festiveTry: ['Tree', 'Heart', 'Egg', 'Pumpkin'],
    rainWarn: 'Warn of rain', rainNote: 'An umbrella every five minutes for an hour if rain is likely within the next twelve hours', rainTime: 'From',
    scores: 'High scores', scoreNew: 'You made it into the high scores!', scoreName: 'Your initials', scoreReset: 'Delete the high scores', scoreAsk: 'Delete all results?',
    fun: 'Fun', funHint: 'Games, pictures, quiz, magic ball, ghost and pet', tryIt: 'Show: {0}', funOff: 'Switch the display on first.',
    ghost: 'Ghost hour', ghostNote: 'At midnight, and at Halloween every hour of the evening', pacman: 'Pac-Man', pacmanNote: 'Eats the old time at every full hour, not at night',
    pet: 'Pet', petNote: 'Drops in twice an hour. Shivers in frost, sweats in the heat and sulks when nobody opens this page for three days', tipsy: 'Tipsy', tipsyNote: 'In the nights to Saturday and Sunday until 5:00 the words stagger when the time changes',
    newYear: 'New Year', newYearNote: 'Counts down the last minute of the year, then fireworks', skyFx: 'Real weather', skyNote: 'Rain, snow and thunderstorms behind the words when it is like that outside. Drizzle does not count. At night only if “At night too” is on for the animation', skyPlace: 'The clock needs your place for this.', skyTry: ['Rain', 'Snow', 'Storm'],
    spell: 'Secret message', spellHint: 'The clock spells with its own letters', spellNote: 'The letters light up one after the other on the front plate. Whoever is watching has to read along.', spellMissing: 'These characters are not on the front plate and are left out: {0}',
    games: 'Games', gamesHint: 'Snake, Tetris and Pong, controlled by phone', gamesNote: 'The game is on the clock, the controls are here or on the arrow keys. After a minute without a key the time comes back.', pongNote: 'For two players, each opens this page on a phone and chooses a side. The clock plays for whoever is missing.', sides: ['Left', 'Right'], stopGame: 'End the game', points: 'Points: {0}', keys: { left: 'Left', right: 'Right', up: 'Up', down: 'Down', turn: 'Turn', drop: 'Drop' },
    moody: 'Comments', moodyHint: 'What the clock says by itself', moodyOn: 'Switch comments on', moodyNote: 'The text scrolls over the clock at the chosen time. Several texts, separated by “ / ”, take turns at random.', moodyAdd: 'Add a comment', moodyText: 'Text', moodyTime: 'Time', moodyDays: 'Days', moodyBad: 'It needs a text, a time and at least one day.', moodyFill: 'Fill in examples', everyDay: 'Every day',
    moodySamples: '1,420,MONDAY? ALREADY? / ONLY FIVE DAYS TO GO\n16,960,WEEKEND! / TIME TO GO HOME\n31,60,GO TO BED / DO YOU KNOW WHAT TIME IT IS?\n127,750,HUNGRY? / LUNCH!',
    on: 'On', off: 'Off', power: 'Display', animation: 'Animation', show: 'Show', digital: 'Digits', brightness: 'Brightness', extraWords: 'Extra words',
    day: 'Day', night: 'Night', back: 'Back', displayOff: 'Display off', noTime: 'No time yet',
    limited: 'Limited to {0} from outside', unlimit: 'Remove limit',
    colors: 'Colours', colorsHint: 'Words and background, day and night', animationHint: 'Moving lights behind the words', words: 'Words', wordsHint: 'Extra words and their colours',
    wordsOn: '{0} switched on', noWords: 'None switched on', text: 'Scrolling text', textHint: 'Send a message across the clock',
    smart: 'Smart home', smartHint: 'Addresses to copy', settings: 'Settings', settingsHint: 'Front plate, time, WiFi, password',
    wordColor: 'Colour of the words', background: 'Background', wordBri: 'Brightness of the words', backBri: 'Brightness of the background', random: 'A new colour every minute', randomNote: 'During the day only',
    nightMode: 'Separate colours and brightness at night', dayStart: 'Day starts at', dayEnd: 'Night starts at', colorValue: 'Own colour',
    fxOn: 'Animation behind the words', effect: 'Effect', running: 'Now playing: {0}', skies: { rain: 'Rain', snow: 'Snow', storm: 'Thunderstorm', sunrise: 'Sunrise' }, search: 'Find an effect', noEffect: 'No effect found', palette: 'Colour palette', speed: 'Speed', intensity: 'Intensity', custom: 'Control {0}', option: 'Option {0}',
    fxColor: ['Colour', 'Background', 'Third colour'], fxBri: 'Brightness of the animation', fxEdge: 'Dark edge around the words', fxNight: 'At night too', fxChange: 'Change the effect', never: 'never', minutes: '{0} min', adjust: 'Adjust', behaviour: 'Behaviour',
    showTitle: 'Show', showNote: 'The animation without words for a short time.', showLength: 'Length', seconds: '{0} s', fxHourly: 'At every full hour', notNight: 'Not at night', showNow: 'Start the show', matrix: 'matrix',
    favorite: 'Favourite', allEffects: 'All', favorites: 'Favourites', noFavorites: 'No favourites yet. Tap the star next to an effect.', favoritesNote: 'The automatic change uses only your favourites.', anyNote: 'The automatic change uses all effects made for a matrix. Mark favourites to choose yourself.',
    timer: 'Kitchen timer', timerHint: 'Countdown in digits or as an hourglass', timerNote: 'The clock counts down. At the end it blinks for a minute with the animation.', sandglass: 'As an hourglass', sandglassHint: 'Sand runs through the whole clock, the last ten seconds count down in digits', timerMinutes: 'Other duration', timerStart: 'Start', timerStop: 'Stop', timerDone: 'Done!', timerLeft: '{0} left',
    mqtt: 'MQTT', mqttNote: 'Connects the clock to an MQTT broker. Home Assistant then finds it by itself, with display, brightness, colour, effects, extra words, scrolling text and timer.', mqttOn: 'Connect by MQTT', mqttHost: 'Address of the broker', mqttHostHint: 'With Home Assistant usually the address of Home Assistant itself', mqttPort: 'Port', mqttUser: 'User', mqttPassword: 'Password', mqttKeep: 'Set. Enter a new one to change it', mqttNoHost: 'Enter the address of the broker first.', mqttPlain: 'The connection is not encrypted. It is best to create a separate user for the clock.',
    mqttStates: { off: 'Not connected', connecting: 'Connecting', connected: 'Connected', password: 'The broker refuses the user or the password', unreachable: 'The broker cannot be reached', paused: 'Stopped, because the clock crashed several times. Switch it off and on again for another attempt' },
    backup: 'Backup', backupNote: 'Saves all settings to a file, the calendar too. WiFi and passwords are not included.', backupSave: 'Save file', backupLoad: 'Load file', backupAsk: 'Use the settings from “{0}”? The present ones will be overwritten.', backupBad: 'This is not a backup of this clock.', backupDone: 'Settings restored',
    memoryLow: 'never below', crash: 'Download crash report', crashNote: 'The clock has crashed at some time and stored a report. It can contain passwords, so do not publish it.',
    weather: 'Outside temperature', weatherHint: 'From the internet, for your place', weatherNote: 'Now and then the clock shows the temperature outside. It asks Open-Meteo every 15 minutes and sends only the place, rounded to about a kilometre and not encrypted.', weatherOn: 'Get the outside temperature', weatherEvery: 'Show by itself', everyMinutes: ['Every {0} minutes', 'Every minute', 'Only on request', 'Every hour'], weatherShow: 'Duration', weatherColor: 'Colour by temperature', weatherColorNote: 'From blue in frost to red in heat', weatherNow: 'Show now',
    weatherStates: { waiting: 'Getting the temperature', failed: 'Open-Meteo cannot be reached at the moment. The clock keeps trying.' }, weatherIs: 'It is {0} outside', weatherNoPlace: 'Search for your place first.', weatherSource: 'Weather data by', doTemperature: 'Show the outside temperature',
    placeSearch: 'Search for a place', placeFind: 'Search', placeNone: 'No place found', placeOffline: 'The search cannot be reached. You can enter latitude and longitude yourself.', placeSet: 'Set to: {0}',
    byTime: 'Fixed times', bySun: 'Sun', place: 'Or latitude and longitude', placeHint: 'For example 52.52, 13.40. In Google Maps: long press on the place', placeBad: 'Please enter it like this: 52.52, 13.40', sunDelay: 'Night begins after sunset', sunToday: 'Today the day lasts from {0} to {1}.', sunAlways: 'Today it stays day all the time.', sunNever: 'Today it stays night all the time.', sunNoPlace: 'Without a location the fixed times are used.', doTimer: 'Kitchen timer in minutes', doTimerOff: 'Stop the kitchen timer',
    calendar: 'Calendar', calendarHint: 'Trash day, birthdays and other dates', calendarNote: 'On these days an extra word lights up by itself. Tap the word on the start page when it is done.', entries: ['{0} date', '{0} dates'],
    trash: 'Trash day', birthday: 'Birthday', otherDate: 'Other date', word: 'Word', repeat: 'Repeat', repeats: { 0: 'Once', 1: 'Every week', 2: 'Every 2 weeks', 3: 'Every 3 weeks', 4: 'Every 4 weeks', 12: 'Every year' },
    weekday: 'Weekday', nextDate: 'Next date', date: 'Date', lightFrom: 'Lights up from', dayBefore: 'The day before', sameDay: 'The same day', lightUntil: 'Until, on the day itself', binColor: 'Colour, for example that of the bin', remove: 'Delete', add: 'Add', edit: 'Edit',
    badTimes: 'The end has to be after the beginning.', badDate: 'Please choose a date.', full: 'The clock has no room for more dates.', notOnPlate: 'Your front plate does not have this word.', next: 'next on {0}', past: 'over', done: '{0} is done', reminded: 'Reminder',
    wordsNote: 'These words light up in addition to the time.', own: 'Own scrolling texts', ownNote: 'Free places: {0} of {1}. A text that is switched on scrolls across the clock at once and then again and again. Several take turns.', ownAdd: 'Add a text', ownFull: 'The clock has no room for that. Shorten or delete a text.', ownText: 'Text', ownEvery: 'Interval', textSpeed: 'Speed of scrolling texts', textSpeeds: ['very slow', 'slow', 'medium', 'fast', 'very fast'], singleWord: 'On this front plate only one phrase lights up at a time. The next one replaces it, a date of the calendar goes first.', boss: 'Boss or lady', bossNote: 'Who is meant in the phrases', message: 'Message', send: 'Send across the clock', sent: 'On its way across the clock', textColor: 'Colour', offNote: 'The display is switched off.',
    smartNote: 'Each address is a plain request, for example for Home Assistant, Shelly or a shortcut.', copy: 'Copy', copied: 'Copied', token: 'Renew the key', tokenNote: 'The addresses contain a secret key because a password is set. After renewing it the old addresses stop working.', tokenDone: 'The new key is valid',
    doOn: 'Display on', doOff: 'Display off', doBri: 'Limit the brightness in percent', doBriAuto: 'Remove the limit', doColor: 'Colour of the words and the background', doWord: 'Extra word on', doWordOff: 'Extra word off', doText: 'Scrolling text', doEffect: 'Start an animation', doEffectOff: 'End the animation', doShow: 'Show, in seconds', doTime: 'Time in digits', doStatus: 'Status as JSON', sampleText: 'Dinner is ready',
    ledPin: 'Data pin of the LED matrix', ledPinNote: 'Change this only if the matrix is connected to another pin. The usual one is GPIO 32.', ledPinAsk: 'Send the data to GPIO {0}? If the matrix is not connected there, it stays dark. This page goes on working, so you can change the pin back here.', ledPinYes: 'Change',
    plate: 'Front plate', transition: 'When the time changes', transitions: ['Switch at once', 'Fade', 'Falling letters', 'Dissolve', 'Typing'], singleMinutes: 'Show single minutes', singleNote: 'In the last row, for example “+ 2 minutes”', digitalOn: 'Large digits every half hour', digitalNote: 'For 15 seconds', showIp: 'Show the address after switching on',
    time: 'Time', zone: 'Time zone', otherZone: 'Other …', zoneText: 'Time zone in POSIX notation', ntp: 'Time server', page: 'This page', theme: 'Appearance', auto: 'Automatic', dark: 'Dark', light: 'Light', language: 'Language',
    wifi: 'WiFi', security: 'Password', firmware: 'Firmware', about: 'About this clock', notSet: 'Not set', isSet: 'Set', device: 'Device', restart: 'Restart', restartAsk: 'Restart the clock?', restarting: 'The clock is restarting', reset: 'Reset everything', resetAsk: 'Delete all settings, WiFi and password included? The clock then opens the WiFi “WordClock”.', cancel: 'Cancel',
    welcome: 'Welcome', welcomeNote: 'Connect the clock to your WiFi and it sets itself.', online: 'Connected to {0}', connecting: 'Connecting', setup: 'Not connected', isOffline: 'Without a router', address: 'Address', signal: 'Signal', networks: 'Networks nearby', scan: 'Search again', scanning: 'Searching …', noNetworks: 'No network found yet', otherNet: 'Another network', ssid: 'Name of the WiFi', wifiPassword: 'WiFi password', open: 'open', connect: 'Connect',
    trying: 'The clock is joining the WiFi. This takes up to 25 seconds.', connected: 'Done. The clock is now in the WiFi “{0}” at the address {1}. Connect your phone to that WiFi again, too.', openClock: 'Open the clock', wrongPassword: 'The password does not fit this WiFi. Please check it and try again.', notfound: 'This WiFi cannot be reached. The clock receives 2.4 GHz only.', failed: 'The connection could not be made. Please try again.',
    offlineTitle: 'Without a router', offlineNote: 'The clock opens its own WiFi “WordClock”. It takes the time from the device that opens this page.', offlineOn: 'Use its own WiFi', offlinePassword: 'Password for its own WiFi', optional: 'Leave empty for an open WiFi, otherwise 8 to 63 characters', offlineAsk: 'The clock now leaves your WiFi. Then join the WiFi “WordClock” and open http://192.168.4.1.', offlineStart: 'Switch over', offlineEnd: 'Connect to the router again', timeSet: 'Take the time from this device', timeDone: 'Time is set',
    securityNote: 'Protects this page. Without a password everybody in the WiFi can change the clock. The password is sent without encryption, so choose one that you use nowhere else.', oldPassword: 'Current password', newPassword: 'New password', passwordLength: '8 to 64 characters', save: 'Save', removePassword: 'Remove password', logout: 'Sign out', saved: 'Saved', forgotten: 'Forgotten? Hold the BOOT button on the board for 10 seconds until the clock turns green.', login: 'Sign in', password: 'Password', badPassword: 'That password is not correct.', wait: 'Too many attempts. Please wait a moment.',
    firmwareNote: 'Or choose a file yourself, for example wordclock-…-update.bin. The clock checks it and keeps the old firmware if something is wrong.', updateNote: 'When you open this page, the clock asks GitHub for the latest version. Nothing is installed unless you start it or switch on automatic updates.', updateAuto: 'Install updates automatically', updateAutoHint: 'At night between 3 and 5 o’clock. The clock restarts then. For this it looks for new versions every day.', updateSearch: 'Looking for a new version …', updateNone: 'You have the latest version.', updateNew: 'Version {0} is available', updateFailed: 'The clock cannot reach GitHub. Is it online?', updateAgain: 'Search again', updateBroken: 'That did not work. The old firmware keeps running.', updateDaily: 'Look for new versions every day', updateDailyHint: 'Also for Home Assistant, where you can start the update then', updateInstall: 'Install now', updateNews: 'What is new?', updateLoad: 'Loading and checking version {0}: {1} %', updateRestart: 'Done. The clock restarts, then this page reloads by itself. Keep the clock powered for another half a minute.', firmwareLocked: 'Set a password first. Without one, everybody in the WiFi could install a foreign firmware.', setPassword: 'Set a password', chooseFile: 'File', upload: 'Upload', uploading: 'Uploading: {0} %', uploadDone: 'Done. The clock is starting the new firmware.', uploadFailed: 'The file was not accepted ({0}). The old firmware keeps running.', version: 'Version', uptime: 'Running for', memory: 'Free memory', hours: '{0} h {1} min',
    originTitle: 'Origin', origin: 'The WordClock 16×16 is a project by AWSW: the case, the front plates and the original code of 2023 come from there. This firmware builds on that code and was made independently.', licenceTitle: 'Licence', licence: 'Free software under the GNU General Public License version 3, without any warranty.', parts: 'Software used',
    lost: 'No connection to the clock. Trying again …', refused: 'The clock did not accept this: {0}', loading: 'Loading …',
  },
};

const stored = {
  get(name) { try { return localStorage.getItem(name); } catch { return null; } },
  set(name, value) { try { localStorage.setItem(name, value); } catch { /* private window */ } },
};
let language = stored.get('language') || (navigator.language.startsWith('de') ? 'de' : 'en');
const t = (key, ...values) => {
  const text = TEXTS[language][key];
  return typeof text === 'string' ? text.replace(/\{(\d)\}/g, (_, i) => values[i]) : text;
};

const ZONES = [
  ['Berlin, Wien, Zürich, Paris, Roma, Madrid, Amsterdam, Stockholm, Warszawa', 'CET-1CEST,M3.5.0,M10.5.0/3'], ['London, Dublin, Lisboa', 'GMT0BST,M3.5.0/1,M10.5.0'],
  ['Athína, Helsinki, București', 'EET-2EEST,M3.5.0/3,M10.5.0/4'], ['İstanbul', '<+03>-3'], ['UTC', 'UTC0'],
  ['New York, Toronto', 'EST5EDT,M3.2.0,M11.1.0'], ['Chicago', 'CST6CDT,M3.2.0,M11.1.0'], ['Denver', 'MST7MDT,M3.2.0,M11.1.0'], ['Phoenix', 'MST7'], ['Los Angeles, Vancouver', 'PST8PDT,M3.2.0,M11.1.0'],
  ['São Paulo, Buenos Aires', '<-03>3'], ['Johannesburg', 'SAST-2'], ['Dubai', '<+04>-4'], ['Delhi', 'IST-5:30'], ['Bangkok, Jakarta', '<+07>-7'], ['Singapore, Hong Kong', '<+08>-8'],
  ['Tokyo', 'JST-9'], ['Sydney, Melbourne', 'AEST-10AEDT,M10.1.0,M4.1.0/3'], ['Auckland', 'NZST-12NZDT,M9.5.0,M4.1.0/3'],
];
const SWATCHES = ['#ffc58a', '#fff1e0', '#ff9a3d', '#ff4b2e', '#ff6fa8', '#8f7bff', '#4fc3ff', '#5fe08a'];
const PARTS = [
  ['WLED 16.1', 'EUPL-1.2', 'https://github.com/wled/WLED'], ['FastLED', 'MIT', 'https://github.com/FastLED/FastLED'],
  ['ESPAsyncWebServer, AsyncTCP', 'LGPL-3.0', 'https://github.com/ESP32Async'],
  ['Arduino core for ESP32', 'LGPL-2.1', 'https://github.com/espressif/arduino-esp32'], ['ESP-IDF', 'Apache-2.0', 'https://github.com/espressif/esp-idf'],
];

/* ---------------------------------------------------------------- small helpers */

const $ = id => document.getElementById(id);

// Creates an element. Texts are never read as HTML.
function h(tag, options = {}, ...children) {
  const element = document.createElement(tag);
  for (const [name, value] of Object.entries(options)) {
    if (name.startsWith('on')) element.addEventListener(name.slice(2), value);
    else if (name in element && typeof value !== 'string') element[name] = value;
    else element.setAttribute(name, value);
  }
  element.append(...children.flat().filter(child => child || child === 0));
  return element;
}

const ICONS = {
  power: 'M12 4v8M7.2 7a7 7 0 1 0 9.6 0', animation: 'M3 9c3-4 6-4 9 0s6 4 9 0M3 16c3-4 6-4 9 0s6 4 9 0', show: 'M12 3v4M12 17v4M3 12h4M17 12h4M6 6l2.5 2.5M15.5 15.5 18 18M18 6l-2.500 2.500M8.500 15.500 6 18',
  digital: 'M7 6v12M4.500 8.500 7 6M12 10h.01M12 15h.01M16 7.500a2 2 0 0 1 4 0c0 3-4 4.500-4 10.500h4', back: 'M15 5l-7 7 7 7', next: 'M9 5l7 7-7 7',
  colors: 'M12 3s6 6.500 6 11a6 6 0 0 1-12 0c0-4.500 6-11 6-11z', words: 'M4 6h16M4 12h9M4 18h13', text: 'M4 5h16v11H9l-5 4z', smart: 'M4 11l8-7 8 7v9H4zM9.500 14a3.500 3.500 0 0 1 5 0M12 17h.01',
  settings: 'M4 7h9M17 7h3M4 17h3M11 17h9M15 5v4M9 15v4', wifi: 'M3 9a13 13 0 0 1 18 0M6.500 12.500a8 8 0 0 1 11 0M10 16a3 3 0 0 1 4 0M12 19h.01', security: 'M6 11h12v9H6zM8.500 11V8a3.500 3.500 0 0 1 7 0v3',
  firmware: 'M12 15V4M8 8l4-4 4 4M5 15v5h14v-5', about: 'M12 11v6M12 7.500h.01M12 3a9 9 0 1 0 0 18 9 9 0 0 0 0-18z', copy: 'M9 9h11v11H9zM15 5H4v11',
  timer: 'M9 3h6M12 3v3M12 6a7.500 7.500 0 1 0 0 15 7.500 7.500 0 0 0 0-15zM12 10v4l2.500 1.500', mqtt: 'M5 19h.01M5 13a6 6 0 0 1 6 6M5 8a11 11 0 0 1 11 11M5 3a16 16 0 0 1 16 16',
  weather: 'M10 14V5a2 2 0 0 1 4 0v9a4 4 0 1 1-4 0zM12 9v8',
  fun: 'M12 3a9 9 0 1 0 0 18 9 9 0 0 0 0-18zM8.500 10h.01M15.500 10h.01M8 14c2 3 6 3 8 0', play: 'M8 5l11 7-11 7z', spell: 'M5 20V10a7 7 0 0 1 14 0v10l-2.300-2-2.400 2-2.300-2-2.300 2-2.400-2zM9.500 11h.01M14.500 11h.01',
  games: 'M7 8h10a5 5 0 0 1 0 10c-2 0-2.500-2-5-2s-3 2-5 2A5 5 0 0 1 7 8zM8 11v4M6 13h4M16 12h.01M18 14h.01', moody: 'M4 5h16v11H9l-5 4zM8 9h8M8 12h5', up: 'M5 15l7-7 7 7', down: 'M5 9l7 7 7-7', turn: 'M19 12a7 7 0 1 1-2-5M19 4v4h-4', drop: 'M12 4v11M7 11l5 5 5-5M5 20h14',
  wake: 'M4 18h16M7 18a5 5 0 0 1 10 0M12 4v5M9.500 6.500 12 4l2.500 2.500M4.500 11.500l1.500 1.500M19.500 11.500 18 13', energy: 'M13 3 6 13.500h5L10.500 21 18 10h-5.500z', signals: 'M6 17V11a6 6 0 0 1 12 0v6l1.500 1.500h-15zM10.500 21h3', pictures: 'M4 20c3 0 4-1 4-3a2.500 2.500 0 0 1 5 0c0 3-4 3.500-9 3zM11.500 14.500 19 5l1.500 1.500-8 9',
  quiz: 'M4 4h7v7H4zM13 13h7v7h-7zM15 5h5M17.500 5v6M5 20l2.500-6 2.500 6M6 18h3', oracle: 'M12 4a8 8 0 1 0 0 16 8 8 0 0 0 0-16zM8.500 9.500a4 4 0 0 1 3-2',
  schedule: 'M12 3a9 9 0 1 0 0 18 9 9 0 0 0 0-18zM12 7.500V12l3 2', plus: 'M12 5v14M5 12h14',
  erase: 'M9 19h11M5 14l8-9 6 5-8 9H9z',
  calendar: 'M4 6h16v14H4zM4 10h16M8 3v5M16 3v5M8 14h3', star: 'M12 3.500l2.600 5.400 5.900.8-4.300 4.100 1 5.900-5.200-2.800-5.200 2.800 1-5.900-4.300-4.100 5.900-.8z',
};
function icon(name) {
  const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
  svg.setAttribute('viewBox', '0 0 24 24');
  svg.setAttribute('class', 'icon');
  svg.setAttribute('aria-hidden', 'true');
  const path = document.createElementNS('http://www.w3.org/2000/svg', 'path');
  path.setAttribute('d', ICONS[name]);
  svg.append(path);
  return svg;
}

let toastTimer;
function toast(text) {
  $('toast').textContent = text;
  $('toast').classList.add('on');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => $('toast').classList.remove('on'), 3500);
}

function ask(text, yes) {
  const dialog = $('confirm'), [no, go] = dialog.querySelectorAll('button');
  dialog.querySelector('p').textContent = text;
  no.textContent = t('cancel');
  go.textContent = yes;
  dialog.showModal();
  return new Promise(resolve => {
    no.onclick = go.onclick = event => { dialog.close(event.target.value); };
    dialog.onclose = () => { resolve(dialog.returnValue === 'yes'); dialog.returnValue = ''; };
  });
}

/* ---------------------------------------------------------------- talking to the clock */

let state, plates, effects;       // settings, status and so on as /api/state sends them
let lineOfRequests = Promise.resolve();

// One request at a time: the clock has little memory for connections. Only the keys of a game do not wait for the others.
let lineOfKeys = Promise.resolve();
function api(path, data) {
  const run = async () => {
    const slow = ['/api/password', '/api/login', '/api/film'].includes(path.split('?')[0]);
    const options = { signal: AbortSignal.timeout(slow ? 15000 : 6000) };
    if (data) Object.assign(options, { method: 'POST', headers: { 'X-WordClock': '1', 'Content-Type': 'application/octet-stream' }, body: data instanceof Uint8Array ? data : new URLSearchParams(data).toString() });
    const response = await fetch(path, options);
    if (response.ok) return response;
    const answer = await response.json().catch(() => ({}));
    const error = new Error(answer.error || response.status);
    error.status = response.status;
    if (response.status === 401 && answer.error === 'login') showLogin();
    throw error;
  };
  if (path.startsWith('/api/key?')) return lineOfKeys = lineOfKeys.then(run).catch(() => {});
  const result = lineOfRequests.then(run);
  lineOfRequests = result.catch(() => {});
  return result;
}

async function post(path, data = {}) {
  try {
    const response = await api(path, data);
    return await response.json();
  } catch (error) {
    if (error.message !== 'login') toast(error.status ? t('refused', error.message) : t('lost'));
    return null;
  }
}

// Changes are shown at once and sent together, the next bundle only after the answer to the last one.
let pending = {}, sending = false;
function set(values) {
  Object.assign(state.settings, values);
  Object.assign(pending, values);
  sync();
  if (!sending) sendPending();
}
async function sendPending() {
  sending = true;
  while (Object.keys(pending).length) {
    const values = pending;
    pending = {};
    const data = Object.fromEntries(Object.entries(values).map(([name, value]) => [name, typeof value === 'boolean' ? +value : value]));
    const answer = await post('/api/settings', data);
    const follows = answer && !('fxId' in values) && !('plate' in values) && answer.revision === state.revision + 1;
    if (follows) state.revision = answer.revision;  // nobody else has changed anything
    else await loadState();
    await new Promise(resolve => setTimeout(resolve, 80));
  }
  sending = false;
}

async function loadState() {
  try {
    const fresh = await (await api('/api/state')).json();
    if (state && state.status.version !== fresh.status.version) return location.reload();  // another firmware brings another page
    Object.assign(fresh.settings, pending);
    state = fresh;
    state.loaded = Date.now();
    sync();
  } catch { /* the frame loop tells about a lost connection */ }
}

async function sendTime() {
  if (await post('/api/time', { time: Math.round(Date.now() / 1000) })) await loadState();
}

/* ---------------------------------------------------------------- the live clock */

const face = {
  canvas: $('face'), target: new Float32Array(768), shown: new Float32Array(768), drawing: false,
  small: h('canvas', { width: 16, height: 16 }), halo: h('canvas', { width: 72, height: 72 }), letters: h('canvas'), mask: h('canvas'),

  layout() {
    const plate = plates && plates[state.settings.plate], size = Math.round(this.canvas.clientWidth * Math.min(devicePixelRatio, 2.5));
    if (!plate || !size || (size === this.size && plate === this.plate)) return;
    this.size = size;
    this.plate = plate;
    for (const canvas of [this.canvas, this.letters, this.mask]) canvas.width = canvas.height = size;
    const context = this.mask.getContext('2d'), rows = plate.grid.length;
    this.margin = size * 0.055;
    const width = (size - 2 * this.margin) / 16, height = (size - 2 * this.margin) / rows;
    const tall = rows === 8, letter = width * (tall ? 1.02 : 0.76);
    context.font = `500 ${letter}px "Avenir Next", Avenir, "Segoe UI", Roboto, system-ui, sans-serif`;
    context.textAlign = 'center';
    context.textBaseline = 'alphabetic';
    context.fillStyle = '#fff';
    plate.grid.forEach((line, row) => [...line].forEach((character, column) => {
      const x = this.margin + (column + 0.5) * width, y = this.margin + (row + 0.5) * height;
      if (character === '.') {  // letter not known: a round window
        context.beginPath();
        context.arc(x, y, width * 0.17, 0, 7);
        context.fill();
        return;
      }
      context.save();
      context.translate(x, y + letter * (tall ? 0.5 : 0.36));
      if (tall) context.scale(0.9, 1.38);
      context.fillText(character, 0, 0);
      context.restore();
    }));
    this.draw();
  },

  // The LED values are linear and small. The eye adapts, so a dark clock is shown darker, but not as dark as it is.
  receive(rgb) {
    const brightest = Math.max(...rgb, 1), level = 0.5 + 0.5 * Math.sqrt(brightest / state.maxBrightness);
    const glow = [0, 0, 0];
    let sum = 0;
    for (let i = 0; i < 768; i++) {
      this.target[i] = 255 * level * Math.pow(rgb[i] / brightest, 1 / 2.2);
      glow[i % 3] += this.target[i];
      sum += rgb[i];
    }
    const peak = Math.max(...glow, 1), root = document.documentElement.style;
    root.setProperty('--glow', glow.map(value => Math.round(255 * value / peak)).join(' '));
    root.setProperty('--light', Math.min(1, 0.35 + Math.sqrt(sum / 768 / state.maxBrightness)) * (sum > 0));
    if (matchMedia('(prefers-reduced-motion: reduce)').matches) this.shown.set(this.target);
    if (!this.drawing) this.step(performance.now());
  },

  step(now) {
    const part = 1 - Math.exp(-(now - (this.last || now - 16)) / 90);
    this.last = now;
    let moving = false;
    for (let i = 0; i < 768; i++) {
      const difference = this.target[i] - this.shown[i];
      if (Math.abs(difference) > 1) moving = true;
      this.shown[i] = Math.abs(difference) > 1 ? this.shown[i] + difference * part : this.target[i];
    }
    this.draw();
    this.drawing = moving;
    if (moving) requestAnimationFrame(time => this.step(time));
    else this.last = 0;
  },

  draw() {
    if (!this.size) return;
    const { size, margin } = this, inner = size - 2 * margin;
    const small = this.small.getContext('2d'), image = small.createImageData(16, 16);
    const paint = (base, share) => {
      for (let i = 0; i < 1024; i++) image.data[i] = i % 4 === 3 ? 255 : base[i % 4] + share * this.shown[(i >> 2) * 3 + i % 4];
      small.putImageData(image, 0, 0);
    };
    // Light that leaves the letters: the LEDs, enlarged softly in two steps
    paint([0, 0, 0], 1);
    const halo = this.halo.getContext('2d');
    halo.imageSmoothingQuality = 'high';
    halo.fillRect(0, 0, 72, 72);
    halo.drawImage(this.small, 4, 4, 64, 64);
    halo.filter = 'blur(2px)';  // Safari leaves it out, that still looks good
    halo.drawImage(this.halo, 0, 0);
    halo.filter = 'none';
    // The letters in the colours of the LEDs; without light they stay just visible
    paint([36, 33, 30], 0.87);
    const letters = this.letters.getContext('2d');
    letters.globalCompositeOperation = 'copy';
    letters.imageSmoothingEnabled = false;
    letters.drawImage(this.small, margin, margin, inner, inner);
    letters.globalCompositeOperation = 'destination-in';
    letters.drawImage(this.mask, 0, 0);
    const context = this.canvas.getContext('2d');
    context.globalCompositeOperation = 'source-over';
    context.fillStyle = '#0a0908';
    context.fillRect(0, 0, size, size);
    context.globalCompositeOperation = 'lighter';
    context.imageSmoothingQuality = 'high';
    context.globalAlpha = 0.34;
    context.drawImage(this.halo, margin - inner / 16, margin - inner / 16, inner * 1.125, inner * 1.125);
    context.globalAlpha = 1;
    context.drawImage(this.letters, 0, 0);
  },
};
new ResizeObserver(() => state && face.layout()).observe($('face'));

let failures = 0, paused = false;
async function watchClock() {
  let wait = 1000;
  if (!document.hidden && !paused && state) {
    try {
      const data = new Uint8Array(await (await api('/api/frame')).arrayBuffer());
      const revision = new DataView(data.buffer).getUint32(0, true);
      face.receive(data.subarray(8));
      wait = state.status.game ? 60 : data[4] ? 130 : 800;
      if (failures > 1) await loadState();
      failures = 0;
      if (revision !== state.revision && !sending) await loadState();
    } catch (error) {
      if (!error.status) failures++;
      wait = 1500;
    }
    $('offline').hidden = failures < 2;
    $('offline').textContent = t('lost');
  }
  setTimeout(watchClock, wait);
}

/* ---------------------------------------------------------------- accent */

const channels = color => [1, 3, 5].map(i => parseInt(color.slice(i, i + 2), 16));
const luminance = rgb => rgb.map(v => v / 255).map(v => v <= 0.04 ? v / 12.92 : ((v + 0.055) / 1.055) ** 2.4).reduce((sum, v, i) => sum + v * [0.2126, 0.7152, 0.0722][i], 0);
const isLight = () => (document.documentElement.dataset.theme === 'light');

// The word colour, mixed with white or black until it can be read on the wall.
function updateAccent() {
  const s = state.settings, light = isLight();
  let rgb = channels(state.status.night ? s.wordNight : s.wordDay);
  if (Math.max(...rgb) < 40) rgb = [200, 200, 200];
  const wall = light ? 0.68 : 0.012, goal = 5;
  const contrast = () => { const l = luminance(rgb); return light ? (wall + 0.05) / (l + 0.05) : (l + 0.05) / (wall + 0.05); };
  if (light) rgb = rgb.map(v => 255 * (v / 255) ** 1.9);  // stays a colour when it gets darker
  for (let i = 0; i < 60 && contrast() < goal; i++) rgb = rgb.map(v => light ? v * 0.95 : v + (255 - v) * 0.06);
  const root = document.documentElement.style;
  root.setProperty('--accent', `rgb(${rgb.map(Math.round).join(' ')})`);
  root.setProperty('--on-accent', luminance(rgb) > 0.2 ? '#17120d' : '#fff');
}

function applyTheme() {
  const choice = stored.get('theme') || 'auto';
  const light = choice === 'light' || (choice === 'auto' && matchMedia('(prefers-color-scheme: light)').matches);
  document.documentElement.dataset.theme = light ? 'light' : 'dark';
  document.querySelector('meta[name=theme-color]').content = light ? '#eeebe6' : '#161413';
  if (state) updateAccent();
}
matchMedia('(prefers-color-scheme: light)').addEventListener('change', applyTheme);

/* ---------------------------------------------------------------- controls

   Every control registers a function that brings it up to date with `state`. */

let updaters = [];
function sync() {
  if (!state) return;
  updateAccent();
  face.layout();
  const { status, settings } = state;
  $('clocktime').textContent = status.time || t('noTime');
  $('daypart').textContent = !settings.on ? t('displayOff') : settings.night ? t(status.night ? 'night' : 'day') : '';
  $('face').setAttribute('aria-label', !settings.on ? t('displayOff') : status.sentence || status.time || 'WordClock');
  for (const update of updaters) update();
}
function live(element, update) {
  updaters.push(() => update(element));
  return element;
}

const group = (title, ...children) => h('section', { class: 'group' }, title && h('h2', {}, title), ...children);
const rows = (...children) => h('div', { class: 'rows' }, ...children);
const note = text => h('p', { class: 'note' }, text);
const button = (label, onclick, kind = '') => h('button', { type: 'button', class: `button ${kind}`, onclick }, label);
const percent = value => `${Math.round(100 * value / state.maxBrightness)} %`;

function slider({ name, label, min = 0, max = 255, step = 1, format = value => value, get, change }) {
  get = get || (() => state.settings[name]);
  change = change || (value => set({ [name]: value }));
  const output = h('output'), wrap = h('label', { class: 'slider' }, h('span', {}, h('b', {}, label), output));
  wrap.querySelector('b').style.fontWeight = 'inherit';
  const input = h('input', { type: 'range', min: `${min}`, max: `${max}`, step: `${step}`, oninput: () => { show(); change(+input.value); } });
  function show() {
    output.textContent = format(+input.value);
    input.setAttribute('aria-valuetext', output.textContent);
    wrap.style.setProperty('--fill', `${100 * (input.value - min) / (max - min)}%`);
  }
  wrap.append(input);
  return live(wrap, () => { input.value = get(); show(); });
}
const brightness = (name, label) => slider({ name, label, max: state.maxBrightness, format: percent });

function toggle(name, label, hint) {
  const input = h('input', { type: 'checkbox', class: 'switch', role: 'switch', onchange: () => set({ [name]: input.checked }) });
  live(input, () => { input.checked = state.settings[name]; });
  return h('label', { class: 'row' }, h('span', {}, label, hint && h('small', {}, hint)), input);
}

function colorInput(name, label) {
  const input = h('input', { type: 'color', class: 'color', 'aria-label': label, oninput: () => set({ [name]: input.value }) });
  return live(input, () => { input.value = state.settings[name]; });
}
const colorRow = (name, label) => h('div', { class: 'row' }, h('span', {}, label), colorInput(name, label));
function swatches(name) {
  return h('div', { class: 'swatches' }, SWATCHES.map(color => {
    const swatch = h('i');
    swatch.style.setProperty('--c', color);
    return live(h('button', { type: 'button', 'aria-label': color, onclick: () => set({ [name]: color }) }, swatch),
      element => element.setAttribute('aria-pressed', state.settings[name] === color));
  }));
}

function select(options, get, change, label) {
  const element = h('select', { class: 'input', 'aria-label': label, onchange: () => change(element.value) }, options.map(([value, text]) => h('option', { value: `${value}` }, text)));
  return live(element, () => { element.value = get(); });
}
function segments(options, get, change, label) {
  return h('div', { class: 'segments', role: 'group', 'aria-label': label }, options.map(([value, text]) =>
    live(h('button', { type: 'button', onclick: () => change(value) }, text), element => element.setAttribute('aria-pressed', get() === value))));
}
function timeInput(name, label) {
  const input = h('input', { type: 'time', class: 'input short', onchange: () => {
    const [hour, minute] = input.value.split(':').map(Number);
    if (input.value) set({ [name]: hour * 60 + minute });
  } });
  live(input, () => {
    const value = state.settings[name];
    if (document.activeElement !== input) input.value = [value / 60, value % 60].map(v => `${Math.floor(v)}`.padStart(2, '0')).join(':');
  });
  return h('label', { class: 'row' }, h('span', {}, label), input);
}
function textField(label, options = {}, hint) {
  const input = h('input', { class: 'input', type: 'text', autocapitalize: 'off', autocomplete: 'off', spellcheck: 'false', ...options });
  return [h('label', { class: 'field' }, label, input, hint), input];
}
function savedText(name, label) {
  const [field, input] = textField(label, { onchange: () => set({ [name]: input.value.trim() }) });
  live(input, () => { if (document.activeElement !== input) input.value = state.settings[name]; });
  return field;
}
const linkList = names => h('nav', { class: 'links' }, names.map(name => {
  const hint = h('small');
  live(hint, () => { hint.textContent = HINTS[name] ? HINTS[name]() : t(`${name}Hint`); });
  return h('a', { href: `#${name}` }, icon(name), h('span', {}, t(name), hint), icon('next'));
}));
const facts = pairs => {
  const list = h('dl');
  return live(list, () => list.replaceChildren(...pairs().flatMap(([name, value]) => [h('dt', {}, name), h('dd', {}, value)])));
};

const plate = () => plates[state.settings.plate];
const wordOn = i => (state.settings.words >> i & 1) === 1;
// Phrases that share words go out when another one is switched on. Own texts scroll, so they are not in the way.
function switchWord(i) {
  const { words } = state.settings, phrases = (1 << plate().words.length) - 1;
  set({ words: (plate().single && 1 << i & phrases ? words & (1 << i | ~phrases) : words) ^ 1 << i });
}
const BOSSES = ['BOSS', 'LADY', 'LADY BOSS'];
const wordsKey = () => plate().id + state.settings.boss + state.settings.ownTexts;
const wordName = word => plate().boss ? word.replace(/\bBOSS\b/, BOSSES[state.settings.boss]) : word;
/* Own texts in the places that the plate leaves free: see src/own_texts.h. The first line has the last place. */
const PLACES = 30;
const ownPlace = line => PLACES - 1 - line;
const ownLines = () => [...state.settings.ownTexts.split('\n'), ...Array(PLACES).fill('')].slice(0, PLACES - plate().words.length);
const allWords = () => [
  ...plate().words.map((key, place) => ({ place, key, name: wordName(key) })).sort((a, b) => a.name.localeCompare(b.name)),
  ...ownLines().map((name, line) => ({ place: ownPlace(line), key: `#${line + 1}`, name })).filter(word => word.name)];
const reminded = i => (state.status.reminded >> i & 1) === 1;
// A word that the calendar has switched on: the tap means "done".
async function tapWord(i) {
  if (!reminded(i)) return switchWord(i);
  if (wordOn(i)) switchWord(i);
  if (await post('/api/dismiss', { word: i })) toast(t('done', allWords().find(word => word.place === i).name));
}

/* Dates of the calendar, stored as text: see src/reminders.h */
const reminders = () => state.settings.reminders.split(';').filter(Boolean).map(entry => {
  const [word, every, date, from, to, color] = entry.split(',');
  return { word, every: +every, date: date.replace(/(....)(..)(..)/, '$1-$2-$3'), from: +from, to: +to, color: `#${color}` };
});
const reminderText = list => list.map(({ word, every, date, from, to, color }) => [word, every, date.replaceAll('-', ''), from, to, color.slice(1)].join(',')).join(';');
const DAY = 86400000;
const dayOf = date => Date.parse(date) / DAY;  // days since 1970, without time zones
const dateOf = day => new Date(day * DAY).toISOString().slice(0, 10);
const today = () => { const now = new Date(); return Date.UTC(now.getFullYear(), now.getMonth(), now.getDate()) / DAY; };
const showDate = (day, options) => new Date(day * DAY).toLocaleDateString(language, { timeZone: 'UTC', ...options });
const clockText = minutes => [minutes / 60, minutes % 60].map(v => `${Math.floor(v)}`.padStart(2, '0')).join(':');
const minutesOf = text => { const [hour, minute] = text.split(':').map(Number); return hour * 60 + minute; };

// The next day of an entry that is not over yet, or null
function nextDay({ every, date, to }) {
  const now = new Date(), start = today() + (now.getHours() * 60 + now.getMinutes() >= to ? 1 : 0), first = dayOf(date);
  if (every === 0) return first >= start ? first : null;
  if (every === 12) {
    const year = new Date(start * DAY).getUTCFullYear(), [, month, day] = date.split('-').map(Number);
    const inYear = y => Date.UTC(y, month - 1, month === 2 && day === 29 && new Date(Date.UTC(y, 1, 29)).getUTCMonth() !== 1 ? 28 : day) / DAY;
    return inYear(year) >= start ? inYear(year) : inYear(year + 1);
  }
  return first >= start ? first : first + Math.ceil((start - first) / (7 * every)) * 7 * every;
}

function isDue(entry) {
  const now = new Date(), day = nextDay(entry);
  return day !== null && (today() - day) * 1440 + now.getHours() * 60 + now.getMinutes() >= entry.from;
}

const isFavorite = id => (parseInt(state.settings.fxFavorites[id >> 2] || '0', 16) >> (id & 3) & 1) === 1;
function switchFavorite(id) {
  const digits = [...(state.settings.fxFavorites || '0'.repeat(64))];
  digits[id >> 2] = (parseInt(digits[id >> 2], 16) ^ 1 << (id & 3)).toString(16);
  set({ fxFavorites: digits.every(digit => digit === '0') ? '' : digits.join('') });
}

const networkText = () => {
  const { network, ssid } = state.status;
  return network === 'online' ? t('online', ssid) : t({ offline: 'isOffline', setup: 'setup', connecting: 'connecting' }[network]);
};
const effectName = id => {
  const found = effects && effects.effects.find(entry => entry[0] === id);
  return found ? found[1].split('@')[0] : '';
};

// Seconds until the kitchen timer ends, 0 = it does not run
const timerLeft = () => state.status.timer ? Math.max(0, state.status.timer - Math.floor((Date.now() - state.loaded) / 1000)) : 0;

// "6.4 °C", or "" while it is not known
const temperatureText = () => {
  const { temperature } = state.status;
  return typeof temperature === 'number' ? `${temperature.toLocaleString(language, { minimumFractionDigits: 1 })} °C` : '';
};

const HINTS = {
  timer: () => state.status.alarm ? t('timerDone') : timerLeft() ? t('timerLeft', clockText(timerLeft())) : t('timerHint'),
  weather: () => temperatureText() || t('weatherHint'),
  moody: () => t(state.settings.moody ? 'on' : 'moodyHint'),
  wake: () => state.settings.wake ? t('wakeAt', `${clockText(state.settings.wakeTime)}, ${daysText(state.settings.wakeDays)}`) : t('wakeHint'),
  energy: () => energyText().map(([, value]) => value).join(', ') || t('energyHint'),
  mqtt: () => t('mqttStates')[state.status.mqtt],
  calendar: () => { const count = reminders().length; return count ? t('entries')[count === 1 ? 0 : 1].replace('{0}', count) : t('calendarHint'); },
  words: () => { const on = allWords().filter(word => wordOn(word.place)).length; return on ? t('wordsOn', on) : t('noWords'); },
  animation: () => state.status.sky ? t('skies')[state.status.sky] : state.settings.fx ? (effectName(state.status.effect) || t('on')) : t('animationHint'),
  wifi: networkText,
  security: () => t(state.status.hasPassword ? 'isSet' : 'notSet'),
  firmware: () => state.status.newer ? t('updateNew', state.status.latest) : `${t('version')} ${state.status.version}`,
  schedule: () => { const count = plans().length; return count ? t('entries')[count === 1 ? 0 : 1].replace('{0}', count) : t('scheduleHint'); },
  about: () => 'AWSW, GPL-3.0',
};

/* ---------------------------------------------------------------- pages */

function limitNotice() {
  const text = h('span'), row = h('div', { class: 'row note' }, text, button(t('unlimit'), () => post('/api/brightness', { limit: -1 }).then(loadState)));
  return live(row, () => { row.hidden = state.status.limit < 0; text.textContent = t('limited', percent(Math.max(state.status.limit, 0))); });
}

function homePage() {
  const quick = (name, label, onclick, pressed) => {
    const element = h('button', { type: 'button', onclick }, h('i', {}, icon(name)), label);
    return pressed ? live(element, () => element.setAttribute('aria-pressed', pressed())) : element;
  };
  const current = () => state.status.night ? 'wordNightBri' : 'wordDayBri';
  const words = h('div', { class: 'words' });
  live(words, () => {
    if (words.known !== wordsKey()) {
      words.known = wordsKey();
      words.shown = allWords();
      words.replaceChildren(...words.shown.map(({ place, name }) => h('button', { type: 'button', onclick: () => tapWord(place) }, name)));
    }
    [...words.children].forEach((element, index) => {
      const { place: i, key } = words.shown[index];
      const reminder = reminded(i) && reminders().find(entry => entry.word === key && isDue(entry));
      element.setAttribute('aria-pressed', wordOn(i) || reminded(i));
      element.title = reminder ? t('reminded') : '';
      element.style.setProperty('--c', reminder ? reminder.color : state.settings[`wordColor${i}`]);
    });
  });
  return [
    h('div', { class: 'quick' },
      quick('power', t('power'), () => set({ on: !state.settings.on }), () => state.settings.on),
      quick('animation', t('animation'), () => set({ fx: !state.settings.fx }), () => state.settings.fx),
      quick('show', t('show'), () => post('/api/show', { seconds: state.settings.fxShow })),
      quick('digital', t('digital'), () => post('/api/digital'))),
    slider({ label: t('brightness'), max: state.maxBrightness, format: percent, get: () => state.settings[current()], change: value => set({ [current()]: value }) }),
    limitNotice(),
    group(t('extraWords'), words),
    linkList(['colors', 'animation', 'words', 'schedule', 'calendar', 'timer', 'wake', 'weather', 'energy', 'text', 'fun', 'smart', 'settings']),
  ];
}

// Two decimals are exact to a kilometre, and nobody has to know more.
// This page asks for the name of the place, the clock itself only knows the numbers.
function placeField() {
  const chosen = note(''), result = h('p', { class: 'error', role: 'status' }), list = h('div', { class: 'list' });
  live(chosen, () => {
    const { place, placeName } = state.settings;
    chosen.hidden = !place;
    chosen.textContent = t('placeSet', placeName || place.replace(',', ', '));
  });
  list.hidden = true;
  const [searchField, name] = textField(t('placeSearch'), { type: 'search', required: true, minlength: '2', maxlength: '80', autocomplete: 'address-level2' });
  const find = h('button', { class: 'button' }, t('placeFind'));
  const search = h('form', { class: 'group', onsubmit: async event => {
    event.preventDefault();
    find.disabled = true;
    result.textContent = '';
    list.hidden = true;
    try {
      const response = await fetch(`https://geocoding-api.open-meteo.com/v1/search?count=8&format=json&language=${language}&name=${encodeURIComponent(name.value.trim())}`, { referrerPolicy: 'no-referrer', credentials: 'omit', signal: AbortSignal.timeout(10000) });
      if (!response.ok) throw 0;
      const found = (await response.json()).results || [];
      if (!found.length) result.textContent = t('placeNone');
      list.replaceChildren(...found.map(entry => {
        const region = [...new Set([entry.admin1, entry.country])].filter(part => part && part !== entry.name).join(', ');
        return h('button', { type: 'button', onclick: () => {
          list.hidden = true;
          name.value = '';
          set({ place: [entry.latitude, entry.longitude].map(number => number.toFixed(2)).join(','), placeName: [...`${entry.name}`].slice(0, 23).join('') });
        } }, h('span', {}, entry.name, h('br'), h('small', {}, region)));
      }));
      list.hidden = !found.length;
    } catch { result.textContent = t('placeOffline'); }
    find.disabled = false;
  } }, searchField, h('div', { class: 'actions' }, find));
  const problem = h('span', { class: 'error', role: 'alert' });
  const [field, input] = textField(t('place'), { inputmode: 'text', placeholder: '52.52, 13.40', onchange: () => {
    const numbers = input.value.trim().split(/\s*,\s*|\s+/).map(Number);
    const good = !input.value.trim() || (numbers.length === 2 && Math.abs(numbers[0]) <= 90 && Math.abs(numbers[1]) <= 180);
    problem.textContent = good ? '' : t('placeBad');
    if (good) set({ place: input.value.trim() ? numbers.map(number => number.toFixed(2)).join(',') : '', placeName: '' });
  } }, h('span', {}, t('placeHint')));
  field.append(problem);
  live(input, () => { if (document.activeElement !== input && !problem.textContent) input.value = state.settings.place.replace(',', ', '); });
  return h('div', { class: 'group' }, chosen, search, result, list, field);
}

function colorsPage() {
  const part = (time, title) => group(title,
    rows(colorRow(`word${time}`, t('wordColor'))), swatches(`word${time}`), brightness(`word${time}Bri`, t('wordBri')),
    rows(colorRow(`back${time}`, t('background'))), brightness(`back${time}Bri`, t('backBri')));
  const times = rows(timeInput('dayStart', t('dayStart')), timeInput('dayEnd', t('dayEnd')));
  const place = placeField(), today = note('');
  const delay = slider({ name: 'sunDelay', label: t('sunDelay'), max: 240, step: 10, format: value => t('minutes', value) });
  const sun = h('div', { class: 'group' }, place, delay, today);
  live(sun, () => {
    const { settings, status } = state;
    sun.hidden = !settings.sun;
    times.hidden = settings.sun && !!settings.place;
    today.textContent = !settings.place ? t('sunNoPlace') : status.dayStart < 0 ? t('sunNever') : status.dayStart === status.dayEnd ? t('sunAlways') : t('sunToday', clockText(status.dayStart), clockText(status.dayEnd));
  });
  const night = h('div', { class: 'group' }, segments([[false, t('byTime')], [true, t('bySun')]], () => state.settings.sun, value => set({ sun: value }), t('nightMode')), sun, times, part('Night', t('night')));
  live(night, () => { night.hidden = !state.settings.night; });
  return [part('Day', t('day')), rows(toggle('random', t('random'), t('randomNote')), toggle('night', t('nightMode'))), night];
}

// WLED's description of an effect: "name@sliders and options;colors;palette;flags;defaults".
// An empty name hides a control, "!" stands for the usual name. Without "@" there are the usual controls.
function effectControls(info) {
  const at = info.indexOf('@');
  if (at < 0) return { sliders: [t('speed'), t('intensity')], options: [], colors: t('fxColor'), palette: true, matrix: false };
  const [controls = '', colors = '', palette = '', flags = ''] = info.slice(at + 1).split(';');
  const names = controls ? controls.split(',') : [];
  const usual = [t('speed'), t('intensity'), t('custom', 1), t('custom', 2), t('custom', 3)];
  const label = (name, standard) => name === '!' ? standard : name;
  return {
    sliders: usual.map((standard, i) => label(names[i] || '', standard)),
    options: [0, 1, 2].map(i => label(names[5 + i] || '', t('option', i + 1))),
    colors: (colors ? colors.split(',') : []).slice(0, 3).map((name, i) => label(name, t('fxColor')[i])),
    palette: palette !== '' && isNaN(palette),
    matrix: flags.includes('2'),
  };
}

function loadEffects() {
  if (!effects) api('/api/effects').then(response => response.json()).then(data => { effects = data; sync(); }).catch(() => toast(t('lost')));
}

function animationPage() {
  const list = h('div', { class: 'list', role: 'radiogroup', 'aria-label': t('effect') }), adjust = h('div', { class: 'group' });
  const search = h('input', { class: 'input', type: 'search', placeholder: t('search'), 'aria-label': t('search'), oninput: filter });
  const running = h('p', { class: 'note', 'aria-live': 'polite' });
  live(running, () => {
    const { sky } = state.status;
    running.hidden = sky ? false : !effects || state.status.effect === state.settings.fxId || !state.settings.fxChange;
    running.textContent = t('running', sky ? t('skies')[sky] : effectName(state.status.effect));
  });

  let onlyFavorites = false;
  function filter() {
    const wanted = search.value.trim().toLowerCase();
    for (const row of list.children) row.hidden = !row.textContent.toLowerCase().includes(wanted) || (onlyFavorites && !isFavorite(row.effect));
    empty.hidden = !list.children.length || [...list.children].some(row => !row.hidden);
    empty.textContent = t(onlyFavorites && !state.settings.fxFavorites ? 'noFavorites' : 'noEffect');
    list.hidden = !empty.hidden;
  }
  const choice = segments([[false, t('allEffects')], [true, t('favorites')]], () => onlyFavorites, value => { onlyFavorites = value; sync(); filter(); }, t('effect'));
  const changeNote = note('');
  live(changeNote, () => { changeNote.hidden = !state.settings.fxChange; changeNote.textContent = t(state.settings.fxFavorites ? 'favoritesNote' : 'anyNote'); });
  const empty = h('p', { class: 'note', hidden: true }, t('noEffect'));

  function fill() {
    const sorted = [...effects.effects].sort((a, b) => a[1].localeCompare(b[1]));
    list.replaceChildren(...sorted.map(([id, info]) => {
      const name = info.split('@')[0];
      const star = h('button', { type: 'button', class: 'star', 'aria-label': `${t('favorite')}: ${name}`, onclick: () => switchFavorite(id) }, icon('star'));
      const row = h('div', { class: 'effect' }, h('label', {},
        h('input', { type: 'radio', name: 'effect', value: `${id}`, onchange: () => set({ fxId: id, fx: true }) }),
        h('span', {}, name), effectControls(info).matrix && h('small', {}, ' ', t('matrix'))), star);
      row.effect = id;
      return row;
    }));
  }
  let shownEffect;
  live(list, () => {
    if (!effects) return;
    if (!list.children.length) { fill(); filter(); }
    for (const row of list.children) row.lastChild.setAttribute('aria-pressed', isFavorite(row.effect));
    const id = state.settings.fxId, radio = list.querySelector(`[value="${id}"]`);
    if (id === shownEffect || !radio) return;
    const first = shownEffect === undefined;
    shownEffect = id;
    radio.checked = true;
    if (first) list.scrollTop = radio.closest('.effect').offsetTop - list.offsetTop - 132;
    const { sliders, options, colors, palette } = effectControls(effects.effects.find(entry => entry[0] === id)[1]);
    updaters = updaters.filter(update => !update.adjust);
    const before = updaters.length;
    const names = ['fxSpeed', 'fxIntensity', 'fxC1', 'fxC2', 'fxC3'];
    adjust.replaceChildren(
      ...(palette ? [h('label', { class: 'field' }, t('palette'), select(effects.palettes.map((name, i) => [i, name.replace(/^\* /, '')]), () => state.settings.fxPalette, value => set({ fxPalette: +value }), t('palette')))] : []),
      ...sliders.flatMap((label, i) => label ? [slider({ name: names[i], label, max: i === 4 ? 31 : 255, format: value => `${Math.round(100 * value / (i === 4 ? 31 : 255))} %` })] : []),
      rows(...options.flatMap((label, i) => label ? [toggle(`fxO${i + 1}`, label)] : []), ...colors.flatMap((label, i) => label ? [colorRow(`fxColor${i + 1}`, label)] : [])));
    const added = updaters.slice(before);
    for (const update of added) { update.adjust = true; update(); }
  });

  loadEffects();
  return [
    rows(toggle('fx', t('fxOn'))),
    group(t('effect'), running, choice, search, effects ? '' : live(note(t('loading')), element => { element.hidden = !!effects; }), list, empty),
    group(t('adjust'), brightness('fxBri', t('fxBri')), adjust),
    group(t('behaviour'), slider({ name: 'fxChange', label: t('fxChange'), max: 120, format: value => value ? t('minutes', value) : t('never') }), changeNote, rows(toggle('fxEdge', t('fxEdge')), toggle('fxNight', t('fxNight')))),
    group(t('showTitle'), note(t('showNote')), slider({ name: 'fxShow', label: t('showLength'), min: 5, max: 120, step: 5, format: value => t('seconds', value) }),
      rows(toggle('fxHourly', t('fxHourly'), t('notNight'))), button(t('showNow'), () => post('/api/show', { seconds: state.settings.fxShow }), 'main')),
  ];
}

const speedText = value => t('textSpeeds')[Math.ceil(value / 2) - 1];
const textSpeed = () => slider({ name: 'textSpeed', label: t('textSpeed'), min: 1, max: 10, format: value => `${value} · ${speedText(value)}` });

function wordsPage() {
  const list = h('div', { class: 'rows' }), texts = h('div', { class: 'rows' }), form = h('form', { class: 'group', hidden: true }), ownNote = note('');
  const add = button(t('ownAdd'), () => open(ownLines().indexOf('')));
  let shown;
  live(list, () => {
    if (shown === wordsKey()) return;
    shown = wordsKey();
    const row = ({ place: i, name: word }, edit) => {
      const input = h('input', { type: 'checkbox', class: 'switch', role: 'switch', 'aria-label': word, onchange: () => switchWord(i) });
      const own = live(input, () => { input.checked = wordOn(i); });
      input.checked = wordOn(i);
      const color = colorInput(`wordColor${i}`, `${word}: ${t('textColor')}`);
      color.value = state.settings[`wordColor${i}`];
      return h('div', { class: 'row' }, edit ? h('button', { type: 'button', class: 'owntext', 'aria-label': `${t('edit')}: ${word}`, onclick: edit }, word) : h('span', { class: 'letters' }, word), color, own);
    };
    const words = allWords(), count = plate().words.length;
    list.replaceChildren(...words.slice(0, count).map(word => row(word)));
    texts.replaceChildren(...words.slice(count).map(word => row(word, () => open(ownPlace(word.place)))));
    texts.hidden = !texts.children.length;
    const free = PLACES - words.length;
    ownNote.textContent = t('ownNote', free, PLACES - count);
    add.disabled = !free;
  });

  async function save(line, text) {
    const lines = ownLines();
    lines[line] = text;
    const all = lines.join('\n').replace(/\n+$/, '');
    if (new TextEncoder().encode(all).length > 511) return toast(t('ownFull'));
    form.hidden = true;
    // Without the text its dates go, too: the next text in this place has nothing to do with them.
    const dates = reminders(), left = text ? dates : dates.filter(entry => entry.word !== `#${line + 1}`);
    set({ ownTexts: all, ...left.length < dates.length && { reminders: reminderText(left) } });
  }
  function open(line) {
    const [field, input] = textField(t('ownText'), { maxlength: '120', autocapitalize: 'sentences', required: true });
    const old = ownLines()[line];
    input.value = old;
    form.onsubmit = event => {
      event.preventDefault();
      const text = input.value.replace(/\s+/g, ' ').trim();
      if (text) save(line, text);
    };
    form.replaceChildren(h('h2', {}, t(old ? 'edit' : 'ownAdd')), field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save')),
      button(t('cancel'), () => { form.hidden = true; }), old && button(t('remove'), () => save(line, ''), 'danger')));
    form.hidden = false;
    form.scrollIntoView({ block: 'nearest' });
    input.focus({ preventScroll: true });
  }
  const boss = h('div', { class: 'group' }, segments(BOSSES.map((name, i) => [i, name]), () => state.settings.boss, value => set({ boss: value }), t('boss')), note(t('bossNote')));
  live(boss, () => { boss.hidden = !plate().boss; });
  const single = note(t('singleWord'));
  live(single, () => { single.hidden = !plate().single; });
  return [note(t('wordsNote')), single, boss, list,
    group(t('own'), ownNote, texts, h('div', { class: 'actions' }, add), form,
      slider({ name: 'ownEvery', label: t('ownEvery'), min: 1, max: 60, format: value => t('minutes', value) }), textSpeed())];
}

const BINS = ['#ffd400', '#2f7bff', '#2fd05a', '#c8692c', '#ff3b30', '#ffffff'];

function calendarPage() {
  const list = h('div', { class: 'rows' }), form = h('form', { class: 'group', hidden: true });
  let shown;
  live(list, () => {
    const words = allWords(), nameOf = key => words.find(word => word.key === key)?.name;
    const key = `${state.settings.reminders}|${wordsKey()}|${state.status.time}`;
    if (key === shown) return;
    shown = key;
    list.replaceChildren(...reminders().map((entry, i) => {
      const day = nextDay(entry), swatch = h('i', { class: 'dot' });
      swatch.style.setProperty('--c', entry.color);
      const when = day === null ? t('past') : t('next', showDate(day, { weekday: 'long', day: 'numeric', month: 'long' }));
      return h('button', { type: 'button', class: 'row entry', 'aria-label': `${t('edit')}: ${nameOf(entry.word) ?? entry.word}`, onclick: () => open(entry, i) }, swatch,
        h('span', {}, h('span', { class: 'letters' }, nameOf(entry.word) ?? wordName(entry.word)), h('small', {}, nameOf(entry.word) ? `${t('repeats')[entry.every]}, ${when}` : t('notOnPlate'))), icon('next'));
    }));
    list.hidden = !list.children.length;
  });

  async function save(entries) {
    const text = reminderText(entries);
    if (entries.length > 12 || new TextEncoder().encode(text).length > 639) return toast(t('full'));
    set({ reminders: text });
    form.hidden = true;
    list.scrollIntoView({ block: 'nearest' });
  }

  function open(entry, index) {
    const field = (label, control) => h('label', { class: 'field' }, label, control);
    const options = (pairs, value, change = () => {}) => {
      const element = h('select', { class: 'input', onchange: change }, pairs.map(([key, text]) => h('option', { value: `${key}` }, text)));
      element.value = `${value}`;
      return element;
    };
    const words = allWords().map(({ key, name }) => [key, name]);
    if (!words.some(([key]) => key === entry.word)) words.unshift([entry.word, wordName(entry.word)]);
    const word = options(words, entry.word);
    const every = options(Object.entries(t('repeats')), entry.every, () => arrange());
    // 5 January 1970 was a Monday.
    const weekday = options([4, 5, 6, 7, 8, 9, 10].map(day => [day % 7, showDate(day, { weekday: 'long' })]), dayOf(entry.date) % 7);
    const date = h('input', { type: 'date', class: 'input', min: '1900-01-01', max: '2099-12-31' });
    date.value = entry.every > 0 && entry.every < 5 && nextDay(entry) !== null ? dateOf(nextDay(entry)) : entry.date;
    const before = options([[1, t('dayBefore')], [0, t('sameDay')]], entry.from < 0 ? 1 : 0);
    const from = h('input', { type: 'time', class: 'input', required: true }), to = h('input', { type: 'time', class: 'input', required: true });
    from.value = clockText((entry.from + 1440) % 1440);
    to.value = clockText(entry.to % 1440);
    const color = h('input', { type: 'color', class: 'color', 'aria-label': t('binColor') });
    color.value = entry.color;
    const bins = h('div', { class: 'bins' }, BINS.map(value => {
      const swatch = h('i');
      swatch.style.setProperty('--c', value);
      return h('button', { type: 'button', 'aria-label': value, onclick: () => { color.value = value; } }, swatch);
    }), color);
    const weekdayField = field(t('weekday'), weekday), dateLabel = h('span'), dateField = h('label', { class: 'field' }, dateLabel, date);
    function arrange() {
      const weekly = every.value === '1';
      weekdayField.hidden = !weekly;
      dateField.hidden = weekly;
      dateLabel.textContent = t(+every.value > 1 && +every.value < 5 ? 'nextDate' : 'date');
    }
    arrange();
    const error = h('p', { class: 'note error', role: 'alert' });
    form.onsubmit = event => {
      event.preventDefault();
      let day = dayOf(date.value);
      if (every.value === '1') day = today() + (weekday.value - today() % 7 + 7) % 7;
      const start = minutesOf(from.value) - 1440 * before.value, end = minutesOf(to.value) || 1440;  // 00:00 = the end of the day
      error.textContent = !Number.isFinite(day) ? t('badDate') : start >= end ? t('badTimes') : '';
      if (error.textContent) return;
      const entries = reminders();
      entries.splice(index, 1, { word: word.value, every: +every.value, date: dateOf(day), from: start, to: end, color: color.value });
      save(entries);
    };
    form.replaceChildren(h('h2', {}, index < reminders().length ? t('edit') : t('add')), field(t('word'), word), field(t('repeat'), every), weekdayField, dateField,
      h('div', { class: 'pair' }, field(t('lightFrom'), before), from), field(t('lightUntil'), to), h('div', { class: 'field' }, h('span', { class: 'note' }, t('binColor')), bins), error,
      h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save')), button(t('cancel'), () => { form.hidden = true; }),
        index < reminders().length && button(t('remove'), () => save(reminders().filter((_, i) => i !== index)), 'danger')));
    form.hidden = false;
    form.scrollIntoView({ block: 'nearest' });
    word.focus({ preventScroll: true });
  }

  // The extra word that fits best; the plates name it differently.
  const find = pattern => plate().words.find(name => pattern.test(name)) || plate().words[0];
  const add = values => open({ word: plate().words[0], every: 0, date: dateOf(today() + 1), from: 0, to: 1440, color: '#ff3b30', ...values }, reminders().length);
  return [
    note(t('calendarNote')), list,
    h('div', { class: 'actions' },
      button(t('trash'), () => add({ word: find(/MÜLL|GARBAGE|\bBIN$|BASURA|POUBELLE|SPAZZATURA|RIFIUTI|AFVAL|VUILNIS|SOPOR|SOPHÄMTNING|ŚMIECI/), every: 1, from: -360, to: 540, color: BINS[0] })),
      button(t('birthday'), () => add({ word: find(/GEBURTSTAG|BIRTHDAY|CUMPLEAÑOS|ANNIVERSAIRE|COMPLEANNO|VERJAARDAG|FÖDELSEDAG|URODZINY/), every: 12, color: '#ff6fa8' })),
      button(t('otherDate'), () => add({}))),
    form,
  ];
}

function textPage() {
  const [field, input] = textField(t('message'), { maxlength: '120', autocapitalize: 'sentences', enterkeyhint: 'send' });
  const submit = h('button', { class: 'button main' }, t('send'));
  const off = note(t('offNote'));
  live(off, () => { off.hidden = state.settings.on; submit.disabled = !state.settings.on; });
  return [
    h('form', { class: 'group', onsubmit: async event => {
      event.preventDefault();
      if (input.value.trim() && await post('/api/text', { text: input.value.trim() })) toast(t('sent'));
    } }, field, off, submit),
    group('', rows(colorRow('textColor', t('textColor'))), swatches('textColor'), brightness('textBri', t('brightness')), textSpeed()),
  ];
}

const showSignal = (icon, seconds = 6) => state.settings.on ? post('/api/signal', { icon, seconds }) : toast(t('funOff'));
const startAct = name => state.settings.on ? post('/api/act', { name }) : toast(t('funOff'));

function funPage() {
  const row = (name, hint, act) => {
    const input = h('input', { type: 'checkbox', class: 'switch', role: 'switch', 'aria-label': t(name), onchange: () => set({ [name]: input.checked }) });
    live(input, () => { input.checked = state.settings[name]; });
    return h('div', { class: 'row' }, h('span', {}, t(name), h('small', {}, hint)),
      act && h('button', { type: 'button', class: 'iconbutton', 'aria-label': t('tryIt', t(name)), title: t('tryIt', t(name)), onclick: () => typeof act === 'function' ? act() : startAct(act) }, icon('play')), input);
  };
  const place = h('p', { class: 'note' }, t('skyPlace'), ' ', h('a', { href: '#weather' }, t('weather')));
  live(place, () => { place.hidden = !state.settings.skyFx || !!state.settings.place; });
  return [
    linkList(['games', 'pictures', 'quiz', 'oracle', 'spell', 'moody']),
    rows(row('ghost', t('ghostNote'), 'ghost'), row('pacman', t('pacmanNote'), 'pacman'), row('pet', t('petNote'), 'pet'), row('tipsy', t('tipsyNote'), 'tipsy'), row('newYear', t('newYearNote'), 'newyear'),
      row('moon', t('moonNote'), () => showSignal('moon')), row('festive', t('festiveNote'))),
    h('div', { class: 'actions' }, ['tree', 'heart', 'egg', 'pumpkin'].map((name, i) => button(t('festiveTry')[i], () => showSignal(name)))),
    group('', rows(row('skyFx', t('skyNote'))), place, h('div', { class: 'actions' }, ['rain', 'snow', 'storm'].map((name, i) => button(t('skyTry')[i], () => startAct(name))))),
  ];
}

const plain = text => text.normalize('NFD').replace(/\p{M}/gu, '').toUpperCase().replace(/ẞ|SS$/u, 'S');

function spellPage() {
  const [field, input] = textField(t('message'), { maxlength: '40', autocapitalize: 'characters', enterkeyhint: 'send', oninput: () => check() });
  const missing = h('p', { class: 'note', role: 'status' });
  function check() {
    const known = new Set(plain(plate().grid.join('')));
    const lost = [...new Set(input.value)].filter(letter => letter.trim() && ![...plain(letter)].every(part => known.has(part)));
    missing.hidden = !lost.length;
    missing.textContent = t('spellMissing', lost.join(' '));
  }
  check();
  return [note(t('spellNote')), h('form', { class: 'group', onsubmit: async event => {
    event.preventDefault();
    const text = input.value.trim();
    if (!text) return;
    if (!state.settings.on) return toast(t('funOff'));
    if (await post('/api/spell', { text })) toast(t('sent'));
  } }, field, missing, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('send')))),
  group('', rows(colorRow('textColor', t('textColor'))), swatches('textColor'), brightness('textBri', t('brightness')))];
}

const scores = () => state.settings.scores.split(';').filter(Boolean).map(entry => { const [game, name, points] = entry.split(','); return { game, name, points }; });

function scoreList() {
  const [field, input] = textField(t('scoreName'), { maxlength: '3', autocapitalize: 'characters', autocomplete: 'off', required: true, pattern: '[A-Za-z0-9]{1,3}' });
  const form = h('form', { class: 'group', onsubmit: async event => {
    event.preventDefault();
    if (await post('/api/score', { name: input.value.trim() })) { input.value = ''; await loadState(); }
  } }, h('h2', {}, t('scoreNew')), field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save'))));
  live(form, () => { form.hidden = !scores().some(score => score.name === '???'); });
  const list = h('div', { class: 'scores' });
  live(list, () => list.replaceChildren(...[['snake', 'Snake'], ['tetris', 'Tetris']].map(([game, title]) => {
    const best = scores().filter(score => score.game === game);
    return best.length ? h('div', {}, h('h3', {}, title), h('ol', {}, best.map(({ name, points }) => h('li', {}, h('b', {}, name), h('span', {}, points))))) : '';
  })));
  const all = group(t('scores'), list, h('div', { class: 'actions' }, button(t('scoreReset'), async () => { if (await ask(t('scoreAsk'), t('remove')) && await post('/api/score/reset')) loadState(); }, 'danger')));
  live(all, () => { all.hidden = !scores().length; });
  return h('div', { class: 'group' }, form, all);
}

function gamesPage() {
  let player = 0;
  const game = () => state.status.game;
  const send = key => { if (game()) api(`/api/key?key=${key}&player=${player}`, {}); };
  const start = name => {
    if (!state.settings.on) return toast(t('funOff'));
    post('/api/game', { name }).then(() => setTimeout(loadState, 300));
  };
  const pad = h('div', { class: 'pad' });
  const keyButton = (key, name, label) => h('button', { type: 'button', class: `button ${name}`, 'aria-label': t('keys')[label], oncontextmenu: event => event.preventDefault(),
    onpointerdown: event => { event.preventDefault(); hold(key); }, onpointerup: release, onpointercancel: release, onpointerleave: release,
    onclick: event => { if (!event.detail) tap(key); } }, icon(label === 'left' ? 'back' : label === 'right' ? 'next' : label));
  // Left, right and down are repeated in Tetris; in Pong the paddle moves until the key is let go.
  let repeat, held = '';
  function hold(key) {
    release();
    held = key;
    send(key);
    if (game() === 'tetris' && ['left', 'right', 'down'].includes(key)) repeat = setTimeout(() => { repeat = setInterval(() => send(key), 90); }, 220);
  }
  function release() {
    clearTimeout(repeat);
    clearInterval(repeat);
    if (held && game() === 'pong') send('stop');
    held = '';
  }
  function tap(key) { send(key); if (game() === 'pong') setTimeout(() => send('stop'), 150); }
  const KEYS = { ArrowLeft: 'left', ArrowRight: 'right', ArrowUp: 'up', ArrowDown: 'down', ' ': 'drop' };
  const down = event => { const key = KEYS[event.key]; if (!key || !game()) return; event.preventDefault(); if (!event.repeat) hold(key); };
  const up = event => { if (KEYS[event.key] && KEYS[event.key] === held) release(); };
  addEventListener('keydown', down);
  addEventListener('keyup', up);
  leavePage = () => { release(); removeEventListener('keydown', down); removeEventListener('keyup', up); };

  let shown;
  live(pad, () => {
    pad.hidden = !game();
    if (shown === game()) return;
    shown = game();
    release();
    pad.replaceChildren(...{
      snake: () => [keyButton('up', 'n', 'up'), keyButton('left', 'w', 'left'), keyButton('right', 'e', 'right'), keyButton('down', 's', 'down')],
      tetris: () => [keyButton('up', 'n', 'turn'), keyButton('left', 'w', 'left'), keyButton('right', 'e', 'right'), keyButton('down', 'm', 'down'), keyButton('drop', 's', 'drop')],
      pong: () => [keyButton('up', 'n', 'up'), keyButton('down', 's', 'down')],
    }[shown]?.() || []);
  });
  const side = h('div', { class: 'group' }, segments(t('sides').map((name, i) => [i, name]), () => player, value => { release(); player = value; sync(); }, 'Pong'), note(t('pongNote')));
  live(side, () => { side.hidden = game() !== 'pong'; });
  const points = h('p', { class: 'score', 'aria-live': 'polite' });
  live(points, () => { points.hidden = !game(); points.textContent = game() === 'pong' ? state.status.score : t('points', state.status.score); });
  const end = h('div', { class: 'actions' }, button(t('stopGame'), () => start('off'), 'danger'));
  live(end, () => { end.hidden = !game(); });
  return [
    h('div', { class: 'presets three' }, [['snake', 'Snake'], ['tetris', 'Tetris'], ['pong', 'Pong']].map(([name, label]) =>
      live(button(label, () => start(name)), element => element.classList.toggle('main', game() === name)))),
    points, pad, side, end, scoreList(), note(t('gamesNote')),
  ];
}

/* Comments of the clock, stored as text: see src/comments.h */
const comments = () => state.settings.comments.split('\n').filter(Boolean).map(line => {
  const [days, minute, ...text] = line.split(',');
  return { days: +days, minute: +minute, text: text.join(',') };
});

const dayName = (i, weekday) => showDate(4 + i, { weekday });  // 5 January 1970 was a Monday
const daysText = days => days === 127 ? t('everyDay') : [0, 1, 2, 3, 4, 5, 6].filter(i => days >> i & 1).map(i => dayName(i, 'short')).join(', ');
// Seven buttons, one bit each
const dayChoice = (get, change) => h('div', { class: 'segments', role: 'group', 'aria-label': t('moodyDays') }, [0, 1, 2, 3, 4, 5, 6].map(i =>
  live(h('button', { type: 'button', 'aria-label': dayName(i, 'long'), onclick: event => { change(get() ^ 1 << i); event.currentTarget.setAttribute('aria-pressed', (get() >> i & 1) === 1); } }, dayName(i, 'short')),
    element => element.setAttribute('aria-pressed', (get() >> i & 1) === 1))));

function moodyPage() {
  const list = h('div', { class: 'rows' }), form = h('form', { class: 'group', hidden: true }), fill = h('div', { class: 'actions' });
  let shown;
  live(list, () => {
    if (state.settings.comments === shown) return;
    shown = state.settings.comments;
    list.replaceChildren(...comments().map((entry, i) => h('button', { type: 'button', class: 'row entry', 'aria-label': `${t('edit')}: ${entry.text}`, onclick: () => open(entry, i) },
      h('span', {}, entry.text, h('small', {}, `${clockText(entry.minute)}, ${daysText(entry.days)}`)), icon('next'))));
    list.hidden = !list.children.length;
  });
  function save(entries) {
    const text = entries.map(({ days, minute, text }) => `${days},${minute},${text}`).join('\n');
    if (entries.length > 12 || new TextEncoder().encode(text).length > 639) return toast(t('full'));
    set({ comments: text });
    form.hidden = true;
  }
  function open(entry, index) {
    const [textLabel, text] = textField(t('moodyText'), { maxlength: '120', autocapitalize: 'characters' });
    text.value = entry.text;
    const time = h('input', { type: 'time', class: 'input', required: true });
    time.value = clockText(entry.minute);
    let days = entry.days;
    const choice = dayChoice(() => days, value => { days = value; });
    const error = h('p', { class: 'note error', role: 'alert' }), old = index < comments().length;
    form.onsubmit = event => {
      event.preventDefault();
      const words = text.value.replace(/\s+/g, ' ').trim();
      error.textContent = words && time.value && days ? '' : t('moodyBad');
      if (error.textContent) return;
      const entries = comments();
      entries.splice(index, 1, { days, minute: minutesOf(time.value), text: words });
      save(entries);
    };
    form.replaceChildren(h('h2', {}, t(old ? 'edit' : 'moodyAdd')), textLabel, h('label', { class: 'field' }, t('moodyTime'), time), choice, error,
      h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save')), button(t('cancel'), () => { form.hidden = true; }),
        old && button(t('remove'), () => save(comments().filter((_, i) => i !== index)), 'danger')));
    form.hidden = false;
    sync();
    form.scrollIntoView({ block: 'nearest' });
    text.focus({ preventScroll: true });
  }
  fill.append(button(t('moodyAdd'), () => open({ days: 127, minute: 720, text: '' }, comments().length)));
  const samples = button(t('moodyFill'), () => set({ comments: t('moodySamples'), moody: true }));
  live(samples, () => { samples.hidden = !!state.settings.comments; });
  fill.append(samples);
  return [note(t('moodyNote')), rows(toggle('moody', t('moodyOn'))), list, fill, form];
}

/* The schedule, stored as text: see src/schedule.h */
const plans = () => state.settings.schedule.split(';').filter(Boolean).map(entry => {
  const [days, minute, display, effect, color] = entry.split(',');
  return { days: +days, minute: +minute, display, effect, color: color && `#${color}` };
});

function schedulePage() {
  const list = h('div', { class: 'rows' }), form = h('form', { class: 'group', hidden: true });
  const describe = ({ display, effect, color }) => {
    const says = t('scheduleSays');
    return [display && says[+display], effect && (effect === 'off' ? says[2] : says[3].replace('{0}', effectName(+effect) || effect)), color && says[4]].filter(Boolean).join(', ');
  };
  let shown;
  live(list, () => {
    const key = `${state.settings.schedule}|${!!effects}`;
    if (key === shown) return;
    shown = key;
    list.replaceChildren(...plans().map((entry, i) => {
      const dot = entry.color && h('i', { class: 'dot' });
      if (dot) dot.style.setProperty('--c', entry.color);
      return h('button', { type: 'button', class: 'row entry', onclick: () => open(entry, i) },
        h('span', {}, `${clockText(entry.minute)}  ${describe(entry)}`, h('small', {}, daysText(entry.days))), dot, icon('next'));
    }));
    list.hidden = !list.children.length;
  });
  function save(entries) {
    entries.sort((a, b) => a.minute - b.minute);
    const text = entries.map(({ days, minute, display, effect, color }) => [days, minute, display, effect, color.slice(1)].join(',')).join(';');
    if (entries.length > 12) return toast(t('full'));
    set({ schedule: text });
    form.hidden = true;
  }
  function open(entry, index) {
    const old = index < plans().length, pick = (label, options, value) => {
      const element = h('select', { class: 'input' }, options.map(([key, text]) => h('option', { value: key }, text)));
      element.value = value;
      return [h('label', { class: 'field' }, label, element), element];
    };
    const time = h('input', { type: 'time', class: 'input', required: true });
    time.value = clockText(entry.minute);
    let days = entry.days;
    const [displayField, display] = pick(t('scheduleDisplay'), [['', t('scheduleKeep')], ['1', t('scheduleOn')], ['0', t('scheduleOff')]], entry.display);
    const known = (effects ? effects.effects : []).map(([id, info]) => [`${id}`, info.split('@')[0]]).sort((a, b) => isFavorite(+b[0]) - isFavorite(+a[0]) || a[1].localeCompare(b[1]));
    const [effectField, effect] = pick(t('scheduleEffect'), [['', t('scheduleKeepEffect')], ['off', t('scheduleNoEffect')], ...known.map(([id, name]) => [id, isFavorite(+id) ? `★ ${name}` : name])], entry.effect);
    const change = h('input', { type: 'checkbox', class: 'switch', role: 'switch', onchange: () => arrange() }), color = h('input', { type: 'color', class: 'color', 'aria-label': t('scheduleColor') });
    change.checked = !!entry.color;
    color.value = entry.color || '#ffc58a';
    const swatch = h('div', { class: 'swatches' }, SWATCHES.map(value => {
      const dot = h('i');
      dot.style.setProperty('--c', value);
      return h('button', { type: 'button', 'aria-label': value, onclick: () => { color.value = value; } }, dot);
    }));
    const colorField = h('div', { class: 'row' }, h('span', {}, t('scheduleColor')), color);
    const arrange = () => { colorField.hidden = swatch.hidden = !change.checked; };
    arrange();
    const error = h('p', { class: 'note error', role: 'alert' });
    form.onsubmit = event => {
      event.preventDefault();
      const plan = { days, minute: minutesOf(time.value), display: display.value, effect: effect.value, color: change.checked ? color.value : '' };
      error.textContent = time.value && days && (plan.display || plan.effect || plan.color) ? '' : t('scheduleBad');
      if (error.textContent) return;
      const entries = plans();
      entries.splice(index, 1, plan);
      save(entries);
    };
    form.replaceChildren(h('h2', {}, t(old ? 'edit' : 'scheduleAdd')), h('label', { class: 'field' }, t('moodyTime'), time), dayChoice(() => days, value => { days = value; }),
      effectField, displayField, rows(h('label', { class: 'row' }, h('span', {}, t('scheduleNewColor')), change), colorField), swatch, error,
      h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save')), button(t('cancel'), () => { form.hidden = true; }),
        old && button(t('remove'), () => save(plans().filter((_, i) => i !== index)), 'danger')));
    form.hidden = false;
    sync();
    form.scrollIntoView({ block: 'nearest' });
    time.focus({ preventScroll: true });
  }
  loadEffects();
  return [note(t('scheduleNote')), list, h('div', { class: 'actions' }, button(t('scheduleAdd'), () => open({ days: 127, minute: 1200, display: '', effect: '', color: '' }, plans().length))), form];
}

function copyText(text) {
  // navigator.clipboard exists on encrypted pages only
  const area = h('textarea', { readOnly: true });
  area.value = text;
  document.body.append(area);
  area.select();
  const done = document.execCommand('copy');
  area.remove();
  if (done) toast(t('copied'));
}

function smartPage() {
  const list = h('div', { class: 'rows' });
  let known;
  live(list, () => {
    const { status, token } = state;
    const key = status.hasPassword ? token : '';
    const base = status.network === 'online' ? `http://${status.address}` : location.origin;
    if (known === base + key + plate().id) return;
    known = base + key + plate().id;
    const word = encodeURIComponent(plate().words[0]);
    const commands = [
      ['doOn', 'on'], ['doOff', 'off'], ['doBri', 'brightness?value=40'], ['doBriAuto', 'brightness/auto'], ['doColor', 'color?words=ffc58a&background=000000'],
      ['doWord', `word?name=${word}&on=1&color=ff3b30`], ['doWordOff', `word?name=${word}&on=0`], ['doText', `text?text=${encodeURIComponent(t('sampleText'))}&color=7fd4ff&brightness=60`],
      ['doEffect', 'effect?name=Polar%20Lights'], ['doEffectOff', 'effect/off'], ['doShow', 'show?seconds=20'], ['doTime', 'time'], ['doTimer', 'timer?minutes=5'], ['doTimerOff', 'timer/off'], ['doTemperature', 'temperature'], ['spell', `spell?text=${encodeURIComponent('HELLO')}`], ['doEnergy', 'energy?solar=3200&battery=80&car=55'], ['wakeStop', 'wake/off'], ['oracle', 'oracle'], ['ghost', 'act?name=ghost'], ['pet', 'act?name=pet'], ['doStatus', 'status'],
    ];
    list.replaceChildren(...commands.map(([label, path]) => {
      const url = `${base}/do/${path}${key ? `${path.includes('?') ? '&' : '?'}token=${key}` : ''}`;
      return h('div', { class: 'url' }, h('span', {}, t(label)), h('code', {}, url),
        h('button', { type: 'button', class: 'iconbutton', 'aria-label': `${t('copy')}: ${t(label)}`, onclick: () => copyText(url) }, icon('copy')));
    }));
  });
  const secret = group('', note(t('tokenNote')), h('div', { class: 'actions' }, button(t('token'), async () => {
    if (await post('/api/token')) { await loadState(); toast(t('tokenDone')); }
  })));
  live(secret, () => { secret.hidden = !state.status.hasPassword; });
  return [linkList(['signals']), note(t('smartNote')), secret, list];
}

// Same list as in settings.cpp
const LED_PINS = [2, 4, 5, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33];

function settingsPage() {
  const zone = savedText('tz', t('zoneText'));
  let free = false;
  const isKnown = () => ZONES.some(([, value]) => value === state.settings.tz);
  live(zone, () => { zone.hidden = isKnown() && !free; });
  return [
    linkList(['wifi', 'mqtt', 'security', 'firmware', 'about']),
    group(t('plate'), select(plates.map((entry, i) => [i, entry.name]), () => state.settings.plate, value => set({ plate: +value }), t('plate')),
      h('label', { class: 'field' }, t('transition'), select(t('transitions').map((name, i) => [i, name]), () => state.settings.transition, value => set({ transition: +value }), t('transition'))),
      rows(toggle('minutes', t('singleMinutes'), t('singleNote')), toggle('digital', t('digitalOn'), t('digitalNote')), toggle('showIp', t('showIp')))),
    group(t('time'), h('label', { class: 'field' }, t('zone'), select([...ZONES.map(([name, value]) => [value, name]), ['', t('otherZone')]], () => isKnown() && !free ? state.settings.tz : '',
      value => { free = !value; if (value) set({ tz: value }); else sync(); }, t('zone'))), zone, savedText('ntp', t('ntp'))),
    group(t('page'), segments([['auto', t('auto')], ['dark', t('dark')], ['light', t('light')]], () => stored.get('theme') || 'auto', value => { stored.set('theme', value); applyTheme(); sync(); }, t('theme')),
      segments([['de', 'Deutsch'], ['en', 'English']], () => language, value => { language = value; stored.set('language', value); route(); }, t('language'))),
    group(t('backup'), note(t('backupNote')), h('div', { class: 'actions' }, button(t('backupSave'), saveBackup), button(t('backupLoad'), loadBackup))),
    group(t('device'), h('label', { class: 'field' }, t('ledPin'), select(LED_PINS.map(pin => [pin, `GPIO ${pin}`]), () => state.settings.ledPin,
      async value => { if (await ask(t('ledPinAsk', value), t('ledPinYes'))) set({ ledPin: +value }); else sync(); }, t('ledPin'))), note(t('ledPinNote')), h('div', { class: 'actions' },
      button(t('restart'), async () => { if (await ask(t('restartAsk'), t('restart')) && await post('/api/restart')) toast(t('restarting')); }),
      button(t('reset'), async () => { if (await ask(t('resetAsk'), t('reset')) && await post('/api/reset')) toast(t('restarting')); }, 'danger'))),
  ];
}

/* Backup: the settings as /api/state sends them. The clock checks every value when they come back. */
const NOT_IN_BACKUP = ['ssid', 'offline', 'scores'];
const base64 = bytes => btoa(Array.from(bytes, byte => String.fromCharCode(byte)).join(''));
const bytesOf = text => Uint8Array.from(atob(text), character => character.charCodeAt(0));
async function saveBackup() {
  const settings = Object.fromEntries(Object.entries(state.settings).filter(([name]) => !NOT_IN_BACKUP.includes(name) && name !== 'mqttPassword'));
  const films = {};
  try {
    for (const [i, count] of state.status.films.entries()) if (count) films[i + 1] = base64(filmBytes(await loadFilm(i + 1)));
  } catch { return toast(t('lost')); }
  const url = URL.createObjectURL(new Blob([JSON.stringify({ wordclock: 1, version: state.status.version, settings, films }, null, 1)], { type: 'application/json' }));
  h('a', { href: url, download: `wordclock-${dateOf(today())}.json` }).click();
  setTimeout(() => URL.revokeObjectURL(url), 10000);
}
function loadBackup() {
  const file = h('input', { type: 'file', accept: '.json,application/json' });
  file.onchange = async () => {
    let settings, films;
    try {
      const content = JSON.parse(await file.files[0].text());
      if (content.wordclock !== 1) throw 0;
      // Settings that this version does not know are left out.
      settings = Object.fromEntries(Object.entries(content.settings).filter(([name, value]) => name in state.settings && !NOT_IN_BACKUP.includes(name) && ['string', 'number', 'boolean'].includes(typeof value)));
      if (!Object.keys(settings).length) throw 0;
      films = [1, 2, 3, 4].map(i => {
        if (content.films?.[i]) return bytesOf(content.films[i]);
        const old = content.settings[`picture${i}`];  // up to version 1.8: 256 paints
        return /^[0-9a-f]{256}$/.test(old) ? filmBytes([{ ms: 1000, dots: ofPaints([...old].map(digit => parseInt(digit, 16))) }]) : new Uint8Array();
      });
    } catch { return toast(t('backupBad')); }
    if (!await ask(t('backupAsk', file.files[0].name), t('backupLoad'))) return;
    if (!await post('/api/settings', settings)) return;
    for (const [i, film] of films.entries())
      if ((film.length || state.status.films[i]) && !await post(`/api/film?number=${i + 1}`, film)) return;
    await loadState();
    route();
    toast(t('backupDone'));
  };
  file.click();
}

function timerPage() {
  const display = h('p', { class: 'countdown', role: 'timer' }), stop = button(t('timerStop'), () => run(0), 'danger');
  const show = () => {
    if (!state) return;
    const left = timerLeft();
    display.textContent = state.status.alarm ? t('timerDone') : left ? clockText(left) : '';
    display.hidden = !display.textContent;
    stop.hidden = display.hidden;
  };
  live(display, show);
  const tick = setInterval(() => display.isConnected ? show() : clearInterval(tick), 250);
  async function run(seconds) {
    if (await post('/api/timer', { seconds })) setTimeout(loadState, 700);  // the clock reports twice a second
  }
  const [field, input] = textField(t('timerMinutes'), { type: 'number', min: '1', max: '99', step: '1', required: true, inputmode: 'numeric', placeholder: t('minutes', 25) });
  return [
    note(t('timerNote')), display, stop,
    rows(toggle('sandglass', t('sandglass'), t('sandglassHint'))),
    h('div', { class: 'presets' }, [1, 3, 5, 8, 10, 15, 20, 30].map(minutes => button(t('minutes', minutes), () => run(minutes * 60)))),
    h('form', { class: 'group', onsubmit: event => { event.preventDefault(); run(input.value * 60); } }, field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('timerStart')))),
  ];
}

function weatherPage() {
  const status = h('p', { role: 'status' });
  live(status, () => {
    const { settings, status: now } = state;
    status.hidden = !settings.weather;
    status.className = settings.place && now.weather === 'failed' && !temperatureText() ? 'error' : '';
    status.textContent = !settings.place ? t('weatherNoPlace') : temperatureText() ? t('weatherIs', temperatureText()) : t('weatherStates')[now.weather] || t('weatherStates').waiting;
  });
  const [often, minute, never, hour] = t('everyMinutes');
  const every = select([0, 1, 2, 5, 10, 15, 30, 60].map(value => [value, value === 0 ? never : value === 1 ? minute : value === 60 ? hour : often.replace('{0}', value)]),
    () => state.settings.weatherEvery, value => set({ weatherEvery: +value }), t('weatherEvery'));
  const show = button(t('weatherNow'), () => post('/api/temperature'), 'main');
  live(show, () => { show.disabled = !temperatureText() || !state.settings.on; });
  const options = h('div', { class: 'group' }, placeField(), h('label', { class: 'field' }, t('weatherEvery'), every),
    slider({ name: 'weatherShow', label: t('weatherShow'), min: 3, max: 30, format: value => t('seconds', value) }),
    rows(toggle('weatherColor', t('weatherColor'), t('weatherColorNote'))), h('div', { class: 'actions' }, show));
  live(options, () => { options.hidden = !state.settings.weather; });
  const rainTime = timeInput('rainTime', t('rainTime')), rainPlace = placeField();
  live(rainTime, () => { rainTime.hidden = !state.settings.rainWarn; });
  live(rainPlace, () => { rainPlace.hidden = !state.settings.rainWarn || state.settings.weather; });  // otherwise it is above
  const rain = h('div', { class: 'group' }, rows(toggle('rainWarn', t('rainWarn'), t('rainNote'))), rainTime, rainPlace);
  return [note(t('weatherNote')), rows(toggle('weather', t('weatherOn'))), status, options, rain,
    h('p', { class: 'note' }, `${t('weatherSource')} `, h('a', { href: 'https://open-meteo.com/', target: '_blank', rel: 'noopener noreferrer' }, 'Open-Meteo.com'), ' (CC BY 4.0)')];
}

function wakePage() {
  const stop = h('div', { class: 'actions' }, button(t('wakeStop'), () => post('/api/wake/off'), 'main'));
  live(stop, () => { stop.hidden = !state.status.waking; });
  const options = h('div', { class: 'group' }, timeInput('wakeTime', t('wakeTime')), dayChoice(() => state.settings.wakeDays, value => { if (value) set({ wakeDays: value }); }),
    slider({ name: 'wakeLight', label: t('wakeLight'), min: 5, max: 60, step: 5, format: value => t('minutes', value) }), brightness('wakeBri', t('wakeBri')));
  live(options, () => { options.hidden = !state.settings.wake; });
  return [note(t('wakeNote')), stop, rows(toggle('wake', t('wakeOn'))), options, h('div', { class: 'actions' }, button(t('tryIt', t('wake')), () => startAct('sunrise')))];
}

const energyText = () => {
  const { solar, battery, car } = state.status, kilowatts = (solar / 1000).toLocaleString(language, { maximumFractionDigits: 1, minimumFractionDigits: 1 });
  return [[solar, `${kilowatts} kW`], [battery, `${battery} %`], [car, `${car} %`]].map(([value, text], i) => [t('energyNames')[i], text, value]).filter(([, , value]) => value >= 0);
};

function energyPage() {
  const none = note(t('energyNone')), values = facts(energyText), show = button(t('weatherNow'), () => startAct('energy'), 'main');
  live(none, () => { none.hidden = !!energyText().length; });
  live(show, () => { show.disabled = !energyText().length; });
  const [often, minute, , hour] = t('everyMinutes');
  const every = h('label', { class: 'field' }, t('energyEvery'), select([1, 2, 5, 10, 15, 30, 60].map(value => [value, value === 1 ? minute : value === 60 ? hour : often.replace('{0}', value)]),
    () => state.settings.energyEvery, value => set({ energyEvery: +value }), t('energyEvery')));
  live(every, () => { every.hidden = !state.settings.energy; });
  return [note(t('energyNote')), none, values, rows(toggle('energy', t('energyOn'), t('notNight'))), every, h('div', { class: 'actions' }, show),
    h('p', { class: 'note' }, h('a', { href: '#mqtt' }, 'MQTT'), ', ', h('a', { href: '#smart' }, t('smart')))];
}

const SIGNALS = 'washer bell window door mail phone car battery sun umbrella drop fire warning trash coffee check star cake heart egg pumpkin tree moon'.split(' ');

function signalsPage() {
  const names = t('signalNames').split('|');
  const pick = h('select', { class: 'input', onchange: () => describe() }, SIGNALS.map((name, i) => h('option', { value: name }, names[i])));
  const [field, input] = textField(t('signalText'), { maxlength: '120', oninput: () => describe() });
  const url = h('code'), mqtt = h('code');
  const row = (label, code) => h('div', { class: 'url' }, h('span', {}, label), code, h('button', { type: 'button', class: 'iconbutton', 'aria-label': `${t('copy')}: ${label}`, onclick: () => copyText(code.textContent) }, icon('copy')));
  function describe() {
    const text = input.value.trim(), { status, token } = state;
    url.textContent = `${status.network === 'online' ? `http://${status.address}` : location.origin}/do/signal?icon=${pick.value}${text ? `&text=${encodeURIComponent(text)}` : ''}${status.hasPassword ? `&token=${token}` : ''}`;
    mqtt.textContent = `${pick.value}${text ? `: ${text}` : ''}`;
  }
  live(url, describe);
  return [note(t('signalsNote')), h('form', { class: 'group', onsubmit: event => {
    event.preventDefault();
    if (!state.settings.on) return toast(t('funOff'));
    const text = input.value.trim();
    post('/api/signal', { icon: pick.value, ...(text && { text }) });
  } }, h('label', { class: 'field' }, t('signalPick'), pick), field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('signalTry')))),
  h('div', { class: 'rows' }, row(t('signalUrl'), url), row(t('signalMqtt'), mqtt))];
}

const PAINTS = '000000 ffffff 8a8a8a ff2d2d ff8c1a ffd800 a6ff4d 1fc24a 1fd6c0 5ec8ff 2f6bff 9a4dff ff5fb0 9a5420 3c3c3c ffc58a'.split(' ');

// Colours to compare, made from linear light: OKLab with the saturation instead of the strength of the colour, so that
// dark blue becomes blue and not grey.
function labOf([r, g, b]) {
  const [l, m, s] = [[.4122, .5363, .0515], [.2119, .6807, .1074], [.0883, .2817, .6300]].map(([x, y, z]) => Math.cbrt(x * r + y * g + z * b));
  const light = .2105 * l + .7936 * m - .0041 * s, dark = light + .1;
  return [.5 * light, (1.9780 * l - 2.4286 * m + .4506 * s) / dark, (.0259 * l + .7828 * m - .8087 * s) / dark];
}
const linear = value => (value / 255) ** 2.2;
const unlinear = light => Math.round(255 * light ** (1 / 2.2));
const PAINT_COLORS = PAINTS.map(color => [0, 2, 4].map(i => parseInt(color.slice(i, i + 2), 16)));
const PAINT_LABS = PAINT_COLORS.map(color => labOf(color.map(linear)));
function nearestPaint(light) {
  const lab = labOf(light), far = PAINT_LABS.map(other => Math.hypot(...lab.map((v, i) => v - other[i])));
  return far.indexOf(Math.min(...far));
}

const DOTS = 256;
const isDark = dots => dots.every(value => !value);
const ofPaints = paints => Uint8Array.from(paints.flatMap(paint => PAINT_COLORS[paint]));

// The plain area at the edge becomes dark, starting from the border. Its colour is that of two similar corners.
function removeBack(dots) {
  const at = i => dots.subarray(3 * i, 3 * i + 3), similar = (a, b) => a.every((value, k) => Math.abs(value - b[k]) < 28);
  const corners = [0, 15, 240, 255].map(i => [...at(i)]), back = corners.find((corner, i) => corner.some(Boolean) && corners.some((other, k) => k !== i && similar(corner, other)));
  const todo = back ? [...Array(DOTS).keys()].filter(i => i < 16 || i >= 240 || i % 16 === 0 || i % 16 === 15) : [];
  while (todo.length) {
    const i = todo.pop();
    if (!at(i).some(Boolean) || !similar(back, at(i))) continue;
    at(i).fill(0);
    if (i >= 16) todo.push(i - 16);
    if (i < 240) todo.push(i + 16);
    if (i % 16) todo.push(i - 1);
    if (i % 16 < 15) todo.push(i + 1);
  }
}

// An image as 256 x RGB. Each dot is the average light of its area. With `plain` it is the most frequent of the 16 paints,
// that keeps edges sharp.
function dotsOf(image, { whole, noBack, plain }) {
  const FINE = 8, size = 16 * FINE, { width, height } = image, side = (whole ? Math.max : Math.min)(width, height);
  const context = h('canvas', { width: size, height: size }).getContext('2d', { willReadFrequently: true });
  context.imageSmoothingEnabled = side > size;  // pixel art stays sharp
  context.imageSmoothingQuality = 'high';
  const scale = size / side;
  context.drawImage(image, (size - width * scale) / 2, (size - height * scale) / 2, width * scale, height * scale);
  const { data } = context.getImageData(0, 0, size, size), known = new Map(), dots = new Uint8Array(3 * DOTS);
  for (let dot = 0; dot < DOTS; dot++) {
    const votes = Array(16).fill(0), sum = [0, 0, 0];
    let solid = 0;
    for (let i = 0; i < FINE * FINE; i++) {
      const at = 4 * (((dot >> 4) * FINE + Math.floor(i / FINE)) * size + dot % 16 * FINE + i % FINE);
      if (data[at + 3] < 128) continue;
      solid++;
      const color = [data[at], data[at + 1], data[at + 2]];
      if (!plain) { for (let k = 0; k < 3; k++) sum[k] += LINEAR[color[k]]; continue; }
      const key = color[0] >> 3 << 10 | color[1] >> 3 << 5 | color[2] >> 3;
      if (!known.has(key)) known.set(key, nearestPaint(color.map(linear)));
      votes[known.get(key)]++;
    }
    if (solid * 2 < FINE * FINE) continue;
    dots.set(plain ? PAINT_COLORS[votes.indexOf(Math.max(...votes))] : sum.map(light => unlinear(light / solid)), 3 * dot);
  }
  if (noBack) removeBack(dots);
  return dots;
}
const LINEAR = Array.from({ length: 256 }, (_, value) => linear(value));

// The pictures of a GIF one after the other, on a canvas that is used again. The browser's own decoder works on encrypted
// pages only, and those of the clock are not.
function* gifPictures(data) {
  let at = 13;
  const word = i => data[i] | data[i + 1] << 8, table = (flags, start) => flags & 128 ? data.subarray(start, start + 3 * (2 << (flags & 7))) : null;
  const width = word(6), height = word(8);
  if (String.fromCharCode(...data.subarray(0, 4)) !== 'GIF8' || !width || !height || width * height > 4e7) throw new Error('GIF');
  const common = table(data[10], at);
  if (common) at += common.length;
  const canvas = h('canvas', { width, height }), context = canvas.getContext('2d', { willReadFrequently: true });
  let ms = 100, clear = -1, dispose = 0;
  const pieces = () => {  // a chain of blocks, each with its length in front
    const parts = [];
    while (data[at]) { parts.push(data.subarray(at + 1, at + 1 + data[at])); at += data[at] + 1; }
    at++;
    const all = new Uint8Array(parts.reduce((sum, part) => sum + part.length, 0));
    parts.reduce((to, part) => { all.set(part, to); return to + part.length; }, 0);
    return all;
  };
  while (at < data.length && data[at] !== 0x3b) {
    if (data[at] === 0x21) {
      const control = data[at + 1] === 0xf9;
      at += 2;
      const [flags, low, high, index] = pieces();
      if (!control) continue;
      ms = (low | high << 8) * 10;
      if (ms < 20) ms = 100;  // as browsers do
      clear = flags & 1 ? index : -1;
      dispose = flags >> 2 & 7;
      continue;
    }
    if (data[at] !== 0x2c) return;
    const [left, top, w, tall] = [1, 3, 5, 7].map(i => word(at + i)), flags = data[at + 9];
    at += 10;
    const colors = table(flags, at) || common;
    if (flags & 128) at += colors.length;
    const start = data[at++], pixels = unpackGif(pieces(), start, w * tall);
    if (!colors || !w || !tall) return;
    const patch = new ImageData(w, tall);
    const order = flags & 64 ? [[0, 8], [4, 8], [2, 4], [1, 2]].flatMap(([first, step]) => Array.from({ length: Math.ceil((tall - first) / step) }, (_, i) => first + i * step)) : null;
    for (let i = 0; i < pixels.length; i++) {
      const index = pixels[i], to = 4 * (order ? order[Math.floor(i / w)] * w + i % w : i);
      if (index === clear) continue;
      patch.data.set([colors[3 * index], colors[3 * index + 1], colors[3 * index + 2], 255], to);
    }
    const before = dispose === 3 ? context.getImageData(0, 0, width, height) : null, layer = h('canvas', { width: w, height: tall });
    layer.getContext('2d').putImageData(patch, 0, 0);
    context.drawImage(layer, left, top);
    yield { ms, image: canvas };
    if (before) context.putImageData(before, 0, 0);
    if (dispose === 2) context.clearRect(left, top, w, tall);
    [ms, clear, dispose] = [100, -1, 0];
  }
}

// LZW as GIF uses it
function unpackGif(data, start, length) {
  const end = (1 << start) + 1, before = new Uint16Array(4096), last = new Uint8Array(4096), stack = new Uint8Array(4097), out = new Uint8Array(length);
  let width = start + 1, next = end + 1, old = -1, first = 0, bits = 0, held = 0, to = 0;
  for (let i = 0; i < 1 << start; i++) last[i] = i;
  for (const byte of data) {
    bits |= byte << held;
    held += 8;
    while (held >= width) {
      const code = bits & (1 << width) - 1;
      bits >>>= width;
      held -= width;
      if (code === end) return out;
      if (code === end - 1) { width = start + 1; next = end + 1; old = -1; continue; }
      if (code > next || (code === next && old < 0)) return out;  // damaged
      let depth = 0, entry = code;
      if (code === next) { stack[depth++] = first; entry = old; }
      while (entry > end) { stack[depth++] = last[entry]; entry = before[entry]; }
      first = last[entry];
      stack[depth++] = first;
      while (depth && to < length) out[to++] = stack[--depth];
      if (old >= 0 && next < 4096) {
        before[next] = old;
        last[next++] = first;
        if (next === 1 << width && width < 12) width++;
      }
      old = code;
    }
  }
  return out;
}

/* Films: one or more pictures { ms, dots: 256 x RGB }. The format of the bytes: see src/films.h */
const FILM_MOST = 42;
function filmBytes(pictures) {
  const bytes = new Uint8Array(256 + 768 * pictures.length);
  bytes.set([0x57, 0x43, 0x46, 0x31, pictures.length]);
  pictures.forEach(({ ms, dots }, i) => { bytes.set([ms & 255, ms >> 8], 8 + 2 * i); bytes.set(dots, 256 + 768 * i); });
  return bytes;
}
async function loadFilm(number) {
  const bytes = new Uint8Array(await (await api(`/api/film?number=${number}`)).arrayBuffer());
  return Array.from({ length: bytes[4] }, (_, i) => ({ ms: bytes[8 + 2 * i] | bytes[9 + 2 * i] << 8, dots: bytes.slice(256 + 768 * i, 1024 + 768 * i) }));
}
// At most 42 pictures; the ones left out give their time to the one before.
function thinned(pictures) {
  if (pictures.length <= FILM_MOST) return pictures;
  return Array.from({ length: FILM_MOST }, (_, i) => {
    const [from, to] = [i, i + 1].map(k => Math.floor(k * pictures.length / FILM_MOST));
    return { ms: Math.min(65535, pictures.slice(from, to).reduce((sum, { ms }) => sum + ms, 0)), dots: pictures[from].dots };
  });
}

function picturesPage() {
  const empty = () => ({ ms: 500, dots: new Uint8Array(3 * DOTS) });
  const how = { whole: false, noBack: false, plain: false };
  let number = 1, paint = PAINTS[3], last = null, cursor = 0, seconds = 60;
  let film = [empty()], place = 0, source = null;  // source: the files that the options below work on
  let known = -1, timer = 0, saving = Promise.resolve();
  const canvas = h('canvas', { class: 'easel', width: 640, height: 640, tabindex: '0', role: 'img', 'aria-label': t('pictureCanvas') });
  const context = canvas.getContext('2d'), strip = h('div', { class: 'film', role: 'group', 'aria-label': t('filmPictures') });
  const isEmpty = () => film.every(({ dots }) => isDark(dots));

  function draw() {
    context.fillStyle = '#0b0a09';
    context.fillRect(0, 0, 640, 640);
    const { dots } = film[place];
    for (let i = 0; i < DOTS; i++) {
      const color = dots.subarray(3 * i, 3 * i + 3);
      context.fillStyle = color.some(Boolean) ? `rgb(${color.join()})` : '#1d1b19';
      context.beginPath();
      context.roundRect(i % 16 * 40 + 3, (i >> 4) * 40 + 3, 34, 34, 8);
      context.fill();
    }
    if (strip.children[place]) drawSmall(strip.children[place].firstChild, dots);
    if (!canvas.matches(':focus-visible')) return;
    context.strokeStyle = '#fff';
    context.lineWidth = 4;
    context.strokeRect(cursor % 16 * 40 + 2, (cursor >> 4) * 40 + 2, 36, 36);
  }
  function drawSmall(small, dots) {
    const image = new ImageData(16, 16);
    for (let i = 0; i < DOTS; i++) image.data.set([dots[3 * i], dots[3 * i + 1], dots[3 * i + 2], 255], 4 * i);
    small.getContext('2d').putImageData(image, 0, 0);
  }
  function show() {  // after other pictures have come
    place = Math.min(place, film.length - 1);
    strip.replaceChildren(...film.map(({ dots }, i) => {
      const small = h('canvas', { width: 16, height: 16 });
      drawSmall(small, dots);
      return h('button', { type: 'button', 'aria-label': t('filmPicture', i + 1, film.length), 'aria-pressed': `${i === place}`, onclick: () => { place = i; show(); } }, small);
    }));
    strip.children[place].scrollIntoView({ block: 'nearest', inline: 'nearest' });
    draw();
    sync();
  }

  // The clock gets the whole film a moment after the last change.
  function changed() {
    clearTimeout(timer);
    timer = setTimeout(save, 700);
  }
  function save() {
    if (!timer) return saving;
    clearTimeout(timer);
    timer = 0;
    const path = `/api/film?number=${number}`, bytes = isEmpty() ? new Uint8Array() : filmBytes(film);
    return saving = saving.then(() => post(path, bytes)).then(answer => {
      if (answer) known = answer.changes;
      else if (!timer) toast(t('filmFailed'));
    });
  }
  async function load() {
    const wanted = number;
    known = state.status.filmChanges;
    const pictures = state.status.films[number - 1] ? await loadFilm(number).catch(() => null) : [];
    if (!pictures || wanted !== number || timer || last) return;
    film = pictures.length ? pictures : [empty()];
    show();
  }
  leavePage = () => { save(); };

  function setDot(i) { film[place].dots.set([0, 2, 4].map(k => parseInt(paint.slice(k, k + 2), 16)), 3 * i); }
  // Also the dots between two positions of a fast finger
  function strokeTo(event) {
    const box = canvas.getBoundingClientRect(), at = [event.clientX - box.left, event.clientY - box.top].map(v => Math.floor(v / box.width * 16));
    const from = last || at, steps = Math.max(Math.abs(at[0] - from[0]), Math.abs(at[1] - from[1]), 1);
    for (let i = 0; i <= steps; i++) {
      const [x, y] = [0, 1].map(k => Math.round(from[k] + (at[k] - from[k]) * i / steps));
      if (x >= 0 && x < 16 && y >= 0 && y < 16) setDot(y * 16 + x);
    }
    last = at;
    draw();
  }

  async function convert() {
    const pictures = [];
    for (const chosen of source) {
      if (chosen instanceof ImageBitmap) pictures.push({ ms: source.length > 1 ? 1000 : 500, dots: dotsOf(chosen, how) });
      else for (const { ms, image } of gifPictures(chosen)) {
        pictures.push({ ms, dots: dotsOf(image, how) });
        if (pictures.length >= 1000) break;
        if (pictures.length % 20 === 0) await new Promise(resolve => setTimeout(resolve));
      }
    }
    if (!pictures.length) throw new Error('empty');
    if (pictures.length > FILM_MOST) toast(t('filmThinned', pictures.length));
    film = thinned(pictures);
    place = 0;
    show();
    changed();
    if (isEmpty()) toast(t('pictureBlank'));
  }
  const file = h('input', { type: 'file', accept: 'image/*', multiple: true, hidden: true, onchange: async () => {
    const files = [...file.files];
    file.value = '';  // the same file may be chosen again
    if (!files.length) return;
    if (!source && !isEmpty() && !await ask(t('pictureReplace'), t('pictureReplaceYes'))) return;
    const before = source;
    try {
      source = [];
      for (const chosen of files) {
        const bytes = new Uint8Array(await chosen.arrayBuffer());
        source.push(String.fromCharCode(...bytes.subarray(0, 4)) === 'GIF8' ? bytes : await createImageBitmap(chosen));
      }
      await convert();
    } catch { source = before; toast(t('pictureBad')); }
    sync();
  } });
  const option = (name, label, hint) => {
    const input = h('input', { type: 'checkbox', class: 'switch', role: 'switch', onchange: () => { how[name] = input.checked; convert(); } });
    return h('label', { class: 'row' }, h('span', {}, label, h('small', {}, hint)), input);
  };
  const options = rows(option('whole', t('pictureWhole'), t('pictureWholeHint')), option('noBack', t('pictureNoBack'), t('pictureNoBackHint')), option('plain', t('plainColors'), t('plainColorsHint')));
  live(options, () => { options.hidden = !source; });
  const byHand = () => { if (source) { source = null; sync(); } };  // the options would undo the strokes

  canvas.onpointerdown = event => { event.preventDefault(); byHand(); canvas.setPointerCapture(event.pointerId); last = null; strokeTo(event); };
  canvas.onpointermove = event => { if (last) strokeTo(event); };
  canvas.onpointerup = canvas.onpointercancel = () => { if (last) changed(); last = null; };
  canvas.onfocus = canvas.onblur = draw;
  canvas.onkeydown = event => {
    const step = { ArrowLeft: -1, ArrowRight: 1, ArrowUp: -16, ArrowDown: 16 }[event.key];
    if (!step && event.key !== ' ') return;
    event.preventDefault();
    if (step) cursor = (cursor + step + DOTS) % DOTS;
    else { byHand(); setDot(cursor); changed(); }
    draw();
  };
  live(canvas, () => { if (state.status.filmChanges !== known && !last && !timer) saving.then(() => { if (state && state.status.filmChanges !== known && !timer) load(); }); });

  const names = t('paintNames').split('|');
  const colors = h('div', { class: 'paints', role: 'group', 'aria-label': t('textColor') }, PAINTS.map((color, i) => {
    const element = h('button', { type: 'button', 'aria-label': names[i], title: names[i], onclick: () => { paint = color; sync(); } }, i ? '' : icon('erase'));
    element.style.setProperty('--c', `#${color}`);
    return live(element, () => element.setAttribute('aria-pressed', paint === color));
  }));
  const own = h('input', { type: 'color', class: 'color', 'aria-label': t('ownColor'), oninput: () => { paint = own.value.slice(1); sync(); } });
  own.value = '#ff7a00';
  const speed = slider({ label: t('filmTime'), min: 20, max: 3000, step: 10, format: value => `${(value / 1000).toLocaleString(language, { minimumFractionDigits: 2 })} s`,
    get: () => film[place].ms, change: value => { byHand(); for (const picture of film) picture.ms = value; changed(); } });
  const less = button(t('filmRemove'), () => { byHand(); film.splice(place, 1); place = Math.max(0, place - 1); show(); changed(); });
  live(strip, () => { strip.hidden = speed.hidden = less.hidden = film.length < 2; });
  show();
  return [
    note(t('picturesNote')),
    segments([1, 2, 3, 4].map(i => [i, `${i}`]), () => number, async value => {
      await save();
      [number, source, place, film] = [value, null, 0, [empty()]];
      show();
      load();
    }, t('pictures')),
    canvas, strip, colors, rows(h('label', { class: 'row' }, h('span', {}, t('ownColor')), own)), speed,
    h('div', { class: 'actions' }, button(t('filmAdd'), () => {
      if (film.length >= FILM_MOST) return toast(t('filmFull'));
      byHand();
      film.splice(place + 1, 0, { ms: film[place].ms, dots: film[place].dots.slice() });
      place++;
      show();
      changed();
    }), less),
    group('', h('div', { class: 'actions' }, button(t('pictureLoad'), () => file.click()), file), options, note(t('pictureLoadNote'))),
    h('label', { class: 'field' }, t('pictureLong'), select(t('lengths'), () => seconds, value => { seconds = +value; }, t('pictureLong'))),
    h('div', { class: 'actions' }, button(t('pictureShow'), async () => {
      if (isEmpty()) return toast(t('pictureEmpty'));
      await save();
      showSignal(`picture${number}`, seconds);
    }, 'main'), button(t('pictureEnd'), () => startAct('off')), button(t('pictureClear'), async () => {
      if (!await ask(t('pictureClearAsk'), t('pictureClear'))) return;
      [source, place, film] = [null, 0, [empty()]];
      show();
      changed();
      save();
    }, 'danger')),
  ];
}

let solved = 0;
function quizPage() {
  let word = '', hinted = false;
  const status = h('p', { class: 'score', role: 'status' }), hint = note('');
  const [field, input] = textField(t('quizGuess'), { autocomplete: 'off', autocapitalize: 'characters', spellcheck: 'false', enterkeyhint: 'done' });
  const form = h('form', { class: 'group', hidden: true, onsubmit: event => {
    event.preventDefault();
    if (!input.value.trim()) return;
    if (plain(input.value.trim()) === word) { solved++; finish(t('quizRight', word)); } else { status.textContent = t('quizWrong'); input.select(); }
  } }, field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('quizCheck')), button(t('quizHelp'), () => { hinted = true; describe(); }), button(t('quizGive'), () => finish(t('quizWas', word)))));
  function describe() { hint.textContent = word ? [t('quizLength', word.length), hinted && t('quizStart', word[0])].filter(Boolean).join(', ') : solved ? t('quizScore', solved) : ''; }
  function finish(text) {
    status.textContent = text;
    post('/api/spell', { text: word });  // now in the right order
    word = '';
    form.hidden = true;
    describe();
  }
  async function next() {
    if (!state.settings.on) return toast(t('funOff'));
    const count = {};
    for (const letter of plain(plate().grid.join(''))) count[letter] = (count[letter] || 0) + 1;
    const possible = t('quizWords').split(' ').filter(entry => entry !== word && [...entry].every(letter => entry.split(letter).length - 1 <= (count[letter] || 0)));
    const chosen = possible[Math.floor(Math.random() * possible.length)];
    if (!await post('/api/letters', { text: chosen })) return;
    word = chosen;
    hinted = false;
    status.textContent = input.value = '';
    form.hidden = false;
    describe();
    input.focus({ preventScroll: true });
  }
  leavePage = () => { if (word) post('/api/act', { name: 'off' }); };
  describe();
  return [note(t('quizNote')), h('div', { class: 'actions' }, button(t('quizNew'), next, 'main')), status, hint, form];
}

function oraclePage() {
  const [field, input] = textField(t('oracleQuestion'), { maxlength: '200', enterkeyhint: 'send' }), status = h('p', { class: 'score', role: 'status' });
  return [note(t('oracleNote')), h('form', { class: 'group', onsubmit: async event => {
    event.preventDefault();
    if (!state.settings.on) return toast(t('funOff'));
    if (!await post('/api/oracle')) return;
    status.textContent = t('oracleLook');
    setTimeout(() => { status.textContent = ''; input.select(); }, 6000);
  } }, field, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('oracleAsk')))), status];
}

function mqttPage() {
  const status = h('p', { role: 'status' }), hostMissing = note(t('mqttNoHost'));
  live(status, () => {
    const { settings } = state;
    hostMissing.hidden = !settings.mqtt || !!settings.mqttHost;
    status.hidden = !settings.mqtt || !settings.mqttHost;
    status.textContent = t('mqttStates')[state.status.mqtt];
    status.className = ['password', 'unreachable', 'paused'].includes(state.status.mqtt) ? 'error' : '';
  });
  const host = savedText('mqttHost', t('mqttHost'));
  host.append(h('span', {}, t('mqttHostHint')));
  const [portField, port] = textField(t('mqttPort'), { type: 'number', min: '1', max: '65535', onchange: () => { if (port.value && port.checkValidity()) set({ mqttPort: +port.value }); } });
  live(port, () => { if (document.activeElement !== port) port.value = state.settings.mqttPort; });
  const user = savedText('mqttUser', t('mqttUser'));
  user.querySelector('input').maxLength = 64;
  const [passwordField, password] = textField(t('mqttPassword'), { type: 'password', autocomplete: 'new-password', maxlength: '64', onchange: () => {
    set({ mqttPassword: password.value });
    password.value = '';
    toast(t('saved'));
    setTimeout(loadState, 1000);  // forgets the password here
  } });
  live(password, () => { password.placeholder = state.status.hasMqttPassword ? t('mqttKeep') : ''; });
  return [note(t('mqttNote')), rows(toggle('mqtt', t('mqttOn'))), status, hostMissing, group('', host, portField, user, passwordField), note(t('mqttPlain'))];
}

function wifiPage() {
  const [nameField, name] = textField(t('ssid'), { maxlength: '32' });
  const [passwordField, password] = textField(t('wifiPassword'), { type: 'password', maxlength: '63' });
  const list = h('div', { class: 'list' }), result = h('p', { role: 'status' }), open = h('a', { class: 'button main' }, t('openClock'));
  open.style.textDecoration = 'none';
  const connect = h('button', { class: 'button main' }, t('connect')), scan = button(t('scan'), () => post('/api/scan').then(loadState));
  let shown;
  live(list, () => {
    const key = JSON.stringify(state.networks) + state.status.scanning;
    if (key === shown) return;
    shown = key;
    scan.disabled = state.status.scanning;
    scan.textContent = t(state.status.scanning ? 'scanning' : 'scan');
    list.replaceChildren(...state.networks.map(entry => h('button', { type: 'button', onclick: () => {
      name.value = entry.ssid;
      password.value = '';
      (entry.open ? connect : password).focus();
    } }, h('span', {}, entry.ssid), h('small', {}, entry.open ? t('open') : '', ` ${Math.min(100, Math.max(0, 2 * (entry.signal + 100)))} %`))));
    if (!state.networks.length) list.replaceChildren(h('p', { class: 'row note' }, t('noNetworks')));
    list.firstChild.style.paddingInline = '14px';
  });
  const outcome = group('', result, h('div', { class: 'actions' }, open));
  live(outcome, () => {
    const { wifiResult, ssid, address } = state.status;
    result.className = ['', 'trying', 'connected'].includes(wifiResult) ? '' : 'error';
    result.textContent = !wifiResult ? '' : wifiResult === 'connected' ? t('connected', ssid, address) : t(wifiResult === 'password' ? 'wrongPassword' : wifiResult);
    outcome.hidden = !wifiResult || state.settings.offline;
    open.hidden = wifiResult !== 'connected' || location.hostname === address;
    open.href = `http://${address}/`;
    connect.disabled = wifiResult === 'trying';
  });

  const [ownField, own] = textField(t('offlinePassword'), { type: 'password', autocomplete: 'new-password', maxlength: '63' }, t('optional'));
  const enter = h('div', { class: 'group' }, ownField, h('div', { class: 'actions' }, button(t('offlineStart'), async () => {
    if (await ask(t('offlineAsk'), t('offlineStart')) && await post('/api/offline', { on: 1, password: own.value })) loadState();
  })));
  const leave = h('div', { class: 'actions' }, button(t('timeSet'), () => sendTime().then(() => toast(t('timeDone')))), button(t('offlineEnd'), () => post('/api/offline', { on: 0 }).then(loadState)));
  live(enter, () => { enter.hidden = state.settings.offline; });
  live(leave, () => { leave.hidden = !state.settings.offline; });

  if (!state.networks.length && !state.status.scanning) post('/api/scan').then(loadState);
  const first = state.status.network === 'setup' && !state.settings.ssid;
  return [
    first ? group(t('welcome'), note(t('welcomeNote'))) : facts(() => [[t('wifi'), networkText()], [t('address'), state.status.address], ...(state.status.signal ? [[t('signal'), `${state.status.signal} dBm`]] : [])]),
    outcome,
    group(t('networks'), list, h('div', { class: 'actions' }, scan)),
    h('form', { class: 'group', onsubmit: async event => {
      event.preventDefault();
      if (await post('/api/wifi', { ssid: name.value, password: password.value })) { await loadState(); scrollTo(0, 0); }
    } }, nameField, passwordField, h('div', { class: 'actions' }, connect)),
    group(t('offlineTitle'), note(t('offlineNote')), enter, leave),
  ];
}

function securityPage() {
  const [oldField, old] = textField(t('oldPassword'), { type: 'password', autocomplete: 'current-password' });
  const [newField, fresh] = textField(t('newPassword'), { type: 'password', autocomplete: 'new-password', maxlength: '64' }, t('passwordLength'));
  const problem = h('p', { class: 'error', role: 'alert' });
  const change = async value => {
    try {
      await api('/api/password', { old: old.value, new: value });
      old.value = fresh.value = problem.textContent = '';
      toast(t('saved'));
      await loadState();
    } catch (error) {
      problem.textContent = t({ password: 'badPassword', wait: 'wait', length: 'passwordLength' }[error.message] || 'lost');
    }
  };
  const remove = h('div', { class: 'actions' }, button(t('removePassword'), () => change(''), 'danger'), button(t('logout'), () => post('/api/logout').then(loadState)));
  live(remove, () => { remove.hidden = oldField.hidden = !state.status.hasPassword; });
  return [
    note(t('securityNote')),
    h('form', { class: 'group', onsubmit: event => { event.preventDefault(); if (fresh.value) change(fresh.value); } }, oldField, newField, problem, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('save')))),
    remove, note(t('forgotten')),
  ];
}

// The clock itself looks for a new version and loads it; the page only shows how far it is.
function updateGroup() {
  const found = h('h2', { role: 'status' }), news = h('p', { class: 'news' }), more = h('details', {}, h('summary', {}, t('updateNews')), news);
  const bar = h('progress', { max: 100, value: 0, 'aria-label': t('updateInstall') });
  const install = button(t('updateInstall'), () => request('/api/update'), 'main'), again = button(t('updateAgain'), () => request('/api/update/check'));
  let update = { status: '', percent: -1 }, seen = '', timer, quiet = false;
  const rest = on => { if (on !== quiet) paused = quiet = on; };  // the clock needs its memory for the update
  const request = async path => { if (await post(path)) { update = { ...update, status: 'searching' }; describe(); watch(); } };
  function describe() {
    const { status, version, newer, percent, notes } = update, busy = ['searching', 'loading', 'restart'].includes(status);
    found.textContent = { failed: t('updateFailed'), broken: t('updateBroken'), restart: t('updateRestart'), loading: t('updateLoad', version, Math.max(percent, 0)) }[status]
      || (status === 'ok' ? newer ? t('updateNew', version) : t('updateNone') : t('updateSearch'));
    news.textContent = notes || '';
    more.hidden = !newer || !notes;
    bar.hidden = status !== 'loading';
    bar.value = Math.max(percent, 0);
    install.hidden = !newer || busy;
    again.hidden = busy || !status;
  }
  async function watch() {
    clearTimeout(timer);
    if (!found.isConnected) return rest(false);
    try { update = await (await api('/api/update')).json(); } catch { /* the clock restarts or is busy */ }
    if (!found.isConnected) return rest(false);
    describe();
    rest(['searching', 'loading'].includes(update.status));
    if (['searching', 'loading', 'restart'].includes(update.status)) timer = setTimeout(watch, 1000);
  }
  describe();
  setTimeout(async () => { await watch(); if (!['searching', 'loading', 'restart'].includes(update.status)) request('/api/update/check'); });
  live(found, () => { if (seen !== state.status.update) { seen = state.status.update; if (found.isConnected) watch(); } });
  return group('', found, bar, more, h('div', { class: 'actions' }, install, again), note(t('updateNote')), rows(toggle('updates', t('updateDaily'), t('updateDailyHint')), toggle('autoUpdate', t('updateAuto'), t('updateAutoHint'))));
}

function firmwarePage() {
  const locked = group('', note(t('firmwareLocked')), h('div', { class: 'actions' }, h('a', { class: 'button', href: '#security' }, t('setPassword'))));
  locked.querySelector('a').style.textDecoration = 'none';
  const file = h('input', { type: 'file', accept: '.bin', class: 'input', onchange: ready });
  const start = button(t('upload'), upload), bar = h('progress', { max: 100, value: 0, hidden: true, 'aria-label': t('upload') }), message = h('p', { role: 'status' });
  function ready() { start.disabled = paused || !file.files.length; }
  ready();
  function upload() {
    const request = new XMLHttpRequest();  // fetch() does not report the progress
    const finish = (text, bad) => {
      message.textContent = text;
      message.className = bad ? 'error' : '';
      bar.hidden = true;
      paused = false;
      ready();
    };
    paused = true;
    ready();
    bar.hidden = false;
    message.className = '';
    request.upload.onprogress = event => {
      bar.value = 100 * event.loaded / event.total;
      message.textContent = t('uploading', Math.floor(bar.value));
    };
    request.onload = () => {
      if (request.status === 200) return finish(t('uploadDone'));
      let error = request.status;
      try { error = JSON.parse(request.responseText).error; } catch { /* no JSON */ }
      finish(t('uploadFailed', error), true);
    };
    request.onerror = () => finish(t('uploadFailed', t('lost')), true);
    request.open('POST', '/api/firmware');
    request.setRequestHeader('X-WordClock', '1');
    request.setRequestHeader('Content-Type', 'application/octet-stream');
    lineOfRequests.then(() => request.send(file.files[0]));
  }
  const form = group('', note(t('firmwareNote')), h('label', { class: 'field' }, t('chooseFile'), file), h('div', { class: 'actions' }, start), bar, message);
  const crash = group('', note(t('crashNote')), h('div', { class: 'actions' }, h('a', { class: 'button', href: '/api/crash', download: 'wordclock-crash.bin' }, t('crash'))));
  crash.querySelector('a').style.textDecoration = 'none';
  live(crash, () => { crash.hidden = !state.status.crash; });
  live(form, () => { form.hidden = !state.status.hasPassword; locked.hidden = state.status.hasPassword; });
  return [facts(() => [[t('version'), state.status.version], [t('uptime'), t('hours', Math.floor(state.status.uptime / 3600), Math.floor(state.status.uptime / 60) % 60)], [t('memory'), `${Math.round(state.status.memory / 1024)} KB, ${t('memoryLow')} ${Math.round(state.status.memoryLow / 1024)} KB`]]),
    updateGroup(), locked, form, crash];
}

function aboutPage() {
  const link = (text, href) => h('a', { href, target: '_blank', rel: 'noopener noreferrer' }, text);
  return [
    group(t('originTitle'), h('p', {}, t('origin')), h('p', {}, link('github.com/AWSW-de', 'https://github.com/AWSW-de'), h('br'), link('printables.com/@AWSW', 'https://www.printables.com/@AWSW'))),
    group(t('licenceTitle'), h('p', {}, t('licence')), h('p', {}, link('gnu.org/licenses/gpl-3.0', 'https://www.gnu.org/licenses/gpl-3.0'))),
    group(t('parts'), rows(PARTS.map(([name, licence, url]) => h('div', { class: 'row' }, h('span', {}, link(name, url)), h('span', { class: 'note' }, licence))))),
  ];
}

const PAGES = { colors: colorsPage, animation: animationPage, words: wordsPage, schedule: schedulePage, calendar: calendarPage, timer: timerPage, weather: weatherPage, fun: funPage, spell: spellPage, games: gamesPage, moody: moodyPage, wake: wakePage, energy: energyPage, signals: signalsPage, pictures: picturesPage, quiz: quizPage, oracle: oraclePage, mqtt: mqttPage, text: textPage, smart: smartPage, settings: settingsPage, wifi: wifiPage, security: securityPage, firmware: firmwarePage, about: aboutPage };
const PARENT = { signals: 'smart', pictures: 'fun', quiz: 'fun', oracle: 'fun', spell: 'fun', games: 'fun', moody: 'fun', wifi: 'settings', mqtt: 'settings', security: 'settings', firmware: 'settings', about: 'settings' };

let leavePage = () => {};  // what a page wants to do when it is left

function route() {
  if (!state) return;
  const name = location.hash.slice(1), page = PAGES[name];
  document.documentElement.lang = language;
  document.body.classList.toggle('inner', !!page);
  updaters = [];
  leavePage();
  leavePage = () => {};
  const head = page
    ? h('header', { class: 'head' }, h('a', { class: 'iconbutton', href: `#${PARENT[name] || ''}`, 'aria-label': t('back') }, icon('back')), h('h1', {}, t(name)))
    : null;
  $('panel').replaceChildren(...[head, ...(page || homePage)()].filter(Boolean));
  if (page) $('panel').focus({ preventScroll: true });
  scrollTo(0, 0);
  sync();
}
addEventListener('hashchange', route);

/* ---------------------------------------------------------------- start */

function showLogin() {
  if ($('login')) return;
  state = undefined;
  updaters = [];
  const [field, input] = textField(t('password'), { type: 'password', autocomplete: 'current-password' });
  const problem = h('p', { class: 'error', role: 'alert' });
  $('panel').replaceChildren(h('form', { id: 'login', class: 'group', onsubmit: async event => {
    event.preventDefault();
    try {
      await api('/api/login', { password: input.value });
      $('panel').replaceChildren();
      start();
    } catch (error) {
      problem.textContent = t({ password: 'badPassword', wait: 'wait' }[error.message] || 'lost');
      input.select();
    }
  } }, h('h1', {}, t('login')), field, problem, h('div', { class: 'actions' }, h('button', { class: 'button main' }, t('login'))), note(t('forgotten'))));
  input.focus();
}

async function start() {
  try {
    const first = await (await api('/api/state')).json();
    plates = plates || await (await api('/api/plates')).json();
    state = first;
    state.loaded = Date.now();
  } catch (error) {
    if (error.message === 'login') return;
    $('offline').hidden = false;
    $('offline').textContent = t('lost');
    setTimeout(start, 2000);
    return;
  }
  $('offline').hidden = true;
  if (state.status.network === 'setup' && !state.settings.ssid && !location.hash) history.replaceState(null, '', '#wifi');
  route();
  if (!state.status.timeValid || state.settings.offline) sendTime();
}

document.documentElement.lang = language;
applyTheme();
start();
watchClock();
