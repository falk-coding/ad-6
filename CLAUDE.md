# AD-6 (Falk Instruments) – arbetsanteckningar för Claude

Analog-inspirerad trummaskin för mörk techno som VST3 (Mac + Windows) och AU (Mac), byggd med JUCE 8.0.10.
Produkt: **AD-6**, tillverkare: **Falk Instruments** (produktfamilj med mdl4, LS-40 och SH-812 – skin, byggflöde och
sekvenserarprinciper delas med SH-812). Repo: github.com/falk-coding/ad-6. GitHub-verktygen: `owner: falk-coding`, `repo: ad-6`.

## Användaren
Hans: tekniskt kunnig men inte utvecklare, svarar på svenska, vill ha korta skumbara svar (ADHD), komplett lösning direkt.
Kör Reason på Mac. Kostnadsmedveten. Säg emot om något är en dålig idé.

## Hårda regler
1. **Ändra aldrig** `PLUGIN_MANUFACTURER_CODE Falk` / `PLUGIN_CODE Ad6k`, `BUNDLE_ID com.falkinstruments.ad6` eller
   ValueTree-typen `"AD6"` (apvts) efter release – då hittar DAW:arna inte gamla projekt.
2. **Ändra aldrig ett parameter-ID** (`Source/Parameters.h`, prefix per ljud + suffix). Nya parametrar: standardvärde
   som inte ändrar ljudet. Ändra aldrig ordningen på ljuden (index används i mönster, utgångar och bitmasker).
3. Fabrikskit läggs **alltid sist**.
4. Säg aldrig att något är klart förrän `Ad6Tests` och CI (pluginval/auval) är gröna.
5. Av/på-parametrar: `AudioParameterChoice {"Off","On"}`, inte `AudioParameterBool`.
6. **All text i produkten är på engelska** (panel, knappar, tooltips, dialoger, installationsfiler, release-texter).
   Svar till Hans skrivs på svenska. Inga andras varumärken (ingen 808/909/TR i namn, kit eller texter).
7. Hans krav: MIDI-dragning ska ge **separata spår per ljud** (ett spår per ljud i filen, en dragruta per ljud),
   och varje ljud ska kunna gå till **egen utgång**.

## Kostnader (Hans krav, gäller alla repon)
- **Var sparsam med GitHub Actions och annat som kostar pengar.** Publika repon kör gratis (så är det 2026-12), men
  privata repon drar minuter, och macOS/Windows kostar flera
  gånger mer än Linux.
- Bygg och testa i molnmiljön först (JUCE går att bygga där: installera `libasound2-dev libxrandr-dev libxinerama-dev
  libxcursor-dev libxext-dev libxcomposite-dev`, sätt `-DJUCE_DIR=`). Kör alla tester och gärna pluginval lokalt.
- Starta CI **en gång per färdig leverans**, inte per commit. Samla ändringar, pusha sällan till main, kör aldrig om CI "för säkerhets skull".
  Misslyckas ett jobb: läs loggen, rätta lokalt, kör sedan bara om det som behövs.
- Fråga Hans innan något som kostar extra används (betaltjänster, större körningar, många parallella agenter).
- **Byggflödet (2026-12-22):** vanlig push till main = bara Linux. Mac och Windows byggs bara vid release eller Run workflow, efter grönt Linux.
  Bara text ändrad: skriv `[skip ci]` i commit-meddelandet. En release av en synt kostar ca 1 dollar i ett privat repo (Mac är nästan allt).

## Utseende (Falk Instruments-familjen)
- Samma rattar, knappar, LED:er och typsnitt som mdl4/LS-40/SH-812: svarta visarrattar, svarta tryckknappar,
  bärnstens-LED utan glow, svarta försänkta displayer med bärnstenstext.
- AD-6: **askgrå hammarlack** (sval, lite grönblå, östeuropeisk instrumentkänsla) med **svart tryck**.
  `colours::keyText` = ljus text på svarta knappar och mörka menyer.
- Produktnamnet AD-6 (Michroma) uppe till vänster med undertiteln ANALOG DRUM MACHINE, Falk-monogrammet (mörkt,
  `assets/logo_mark.png`) uppe till höger. Inga rackfästen, skruvar i hörnen.
- Färger och typsnitt: `Source/Skin.h`; ritning: `Source/Skin.cpp` (samma kod som SH-812:s skin, andra färger).

## Bygga och testa
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DJUCE_DIR=<lokal JUCE 8.0.10> && cmake --build build
xvfb-run -a build/Ad6Tests_artefacts/Release/Ad6Tests --wav-dir wav --screenshot ad-6.png
```
Testerna: varje ljud (44.1/96 kHz: NaN, klipp, för tyst, klingar ut), stresstest, Main/egen utgång, choke,
sekvenserare med DAW-transport (uppspelning = export per ljud, spårnamn, polymeter, velocity, avstängt ljud efter dragning),
spara/ladda (även pluginval-liknande slumpvärden), mönster A–D/villkor/lås/egna kit, sample-lager, låtform,
skärmdumpar (`ad-6.png`, `-kit`, `-cond`, `-lock`, `-sample`). Delkörning parallellt: `AD6_PART=K/N`. Molnmiljön kan bygga JUCE, se Kostnader.

## Hjälpsidan (gemensam, identisk i alla fyra – ändra alltid alla kopior samtidigt)
- Falk-loggan uppe till höger ÄR hjälpknappen (Hans idé: lätt att minnas), med texten HELP under. Kod: `Source/guide/GuidePanel.h`.
- `guide/together.txt` (alla fyra ihop) är också identisk. `guide/guide.txt` och `guide/controls.txt` är maskinens egna.
- Ny parameter = ny rad i `controls.txt`, annars faller testet. Ljudnamn inom {} testas mot presetlistan. Svenska sökord i `tags:`.
- Helt offline. COPY FOR AI kopierar fråga + inställningar + guide till urklipp. Bygg aldrig in en API-nyckel.

## Release
Release-commit på main → `.github/workflows/build.yml`: Linux (tester + pluginval), macOS (`macos-15-intel`, universal,
ad hoc-signerat, pluginval + auval) och Windows (pluginval). Release: en commit vars meddelande börjar med
`Release vX.Y.Z`, en tagg `v*` eller Run workflow med `release_tag`. Kontrollera att `ad-6-mac.zip` och
`ad-6-windows.zip` finns. Höj `project(... VERSION x.y.z)`.

## Gemensam låtform (AD-6 + SH-812)
`Source/Arrangement.h` (`falk::arr`) är **identisk** i AD-6 och SH-812 (`Source/seq/Arrangement.h`).
Ändra alltid båda samtidigt – annars hamnar breaks/drops på olika takter. Parametern heter `arrForm` i båda
(Off/Classic/Long break/Hypnotic/Short). Break 32 takter (Short: 16), sista 8 = buildup; första takten efter break = drop.
Spåret "Sections" (`sectionNote`): en ton per del, C3 intro … B3 outro – för Reason, som troligen inte läser textmarkörer.

## Var saker finns
| Del | Fil |
|---|---|
| Ljudmodellerna (kick, snare, clap, rim, 3 metall, 3 toms), filter, choke, sample-uppspelning | `Source/Voices.h` |
| Sample-lager: läsa WAV/AIFF/FLAC (mono, max 10 s), inbäddning (FLAC 24 bit base64 + sökväg) | `Source/SampleLayer.*` |
| Rumble (omgjord v1.1): stämd sub på 16-delarna, faslåst till kicken, + mörkt stereorum utan botten; ducking | `Source/Rumble.h` |
| Fabrikskit 1–23, byggaren `K` | `Source/Kits.*` |
| Fabrikskit 24–79 (mönster B–D, kedja, villkor, lås) – nya läggs sist | `Source/KitBank.inc` |
| Parametrar, ljudlista (namn, GM-not, etiketter, standardvärden) | `Source/Parameters.*` |
| Mönster, generering i PPQ, MIDI-fil (typ 1, ett spår per ljud) | `Source/Pattern.*` |
| Ljudtråd, utgångar (Main + 10), transport, MIDI in, export, sample-byte | `Source/PluginProcessor.*` |
| GUI: ljudremsor, rutnät, dragrutor | `Source/PluginEditor.*` |
| Skin (färger, typsnitt, rattar, knappar, LookAndFeel) | `Source/Skin.*` |
| Installation | `packaging/mac`, `packaging/windows` |

## Mönster (v1.1)
- `seq::PatternBank`: A–D + kedja. A sparas i noden "Pattern" som förut, B–D och kedjan i "Bank" (saknas den: B–D = kopior av A).
- Ordningen i `seq::Cond` och `seq::Lock` sparas i projekt – nya sist. Allt räknas ur positionen i låten (uppspelning = export).
- Kedjan läser alltid A:s frö; Reroll sätter samma frö på alla fyra.
- Lås kan inte skrivas i MIDI-filer. `locksForMidi` hämtar dem ur mönstret när sekvensern är av för ljudet och DAW:en spelar noten.
- Egna kit: `.ad6kit` i Dokument/Falk Instruments/AD-6/Kits. Out och Seq följer inte med.

## Status (2026-12, v1.1.0)
v1.1: parameterlås, villkor, mönster A–D med kedja, egna kit, 56 nya kit. Gamla projekt och kit spelar som i v1.0, utom Rumble
som är omgjord från grunden (Hans: den gamla lät dåligt – den var ostämd och Amount styrde inte nivån).

**Kvar:** manual en/sv. Hans testar i Reason: dragning med flera spår, utgångarna på baksidan, lås via dragna klipp.
