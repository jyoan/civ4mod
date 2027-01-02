# Civilizations and leaders

Trait Workshop: Civilizations adds **16 new civilizations** (Vatican, Huns, Hawaii and the Vandals, and in v3 the Mapuche, the Iroquois, Brazil, Venice, Austria, the Minoans, the Hittites, Indonesia, Assyria and Ryukyu, and in v4 Florence and Scythia) and 42 leaders to the 34 civilizations of BtS. It gives each of the 50 civilizations a **civilization trait** (two for Germany, Japan and Byzantium) and each of the 94 leaders you can choose a **unique trait**. A leader has two basic traits (the traits of BtS keep the effects of BtS; new leaders can also have this mod's Maritime, Agricultural and Equestrian traits, see `misc.md`) and the unique trait. There are five exceptions: Hannibal has two unique traits, Charles I and Charles V have no basic trait but play two civilizations, Nerva starts with one basic trait and gains another with each emperor who follows him, and Heracles starts with none and gains one with each labor. This chapter sums up the effect of each trait, and what makes it attractive and different from the others, in a few words.

- The help texts in the game (the screen where you choose the civilization and the leader, the Civilopedia, the text of the flag) have the exact numbers. Here are only the main points. The numbers may change with balance updates.
- The game options No Civilization Traits and No Leader Traits turn off the civilization traits or the unique traits of the leaders (`misc.md`).
- The tags are described in the trait chapters (`trait-economy.md` and the others). To read a trait as an XML example, look for the trait of the same name in `CIV4TraitInfos.xml`.
- Since 3.0 some leaders have likes and dislikes when the AI plays them. Their attitude is worse toward a player that runs a civic they dislike, and they pay more for a resource they want. Slavery is disliked by Lincoln; Police State by Churchill, Roosevelt and De Gaulle; Free Market by Stalin and Mao Zedong; Theocracy by Oda Nobunaga. Wanted resources: Hatshepsut (incense), Genghis Khan (horses), Enrico Dandolo (spices), Dido (dye), Justinian I (silk), Medb (cows).

<!-- glance:start -->
## At a glance

Each civilization has a civilization trait (Germany, Japan and Byzantium have two); each leader has a unique trait of their own (Hannibal has two). "(v3)" marks the leaders that are new in 3.0. Click a civilization to jump to the details of its traits.

| Civilization | Civilization trait | Leaders: unique trait |
|---|---|---|
| [America](#america) | **Declaration of Independence**<br>The only civilization that starts as a colony. Choosing when to break free gives an opening that no other civilization has. | Washington: Minutemen<br>Roosevelt: Arsenal of Democracy<br>Lincoln: Emancipation<br>Kennedy: New Frontier |
| [Arabia](#arabia) | **Last Prophet**<br>The prophet who comes last. Even if you lose the race for religions, the last one is yours, so you need not rush. | Saladin: Coexistence<br>Harun al-Rashid: One Thousand and One Nights |
| [Aztec](#aztec) | **Human Sacrifice**<br>Workers used up like small great people. Fast terraforming and an economy that turns people into resources. | Montezuma: Flower War<br>Itzcoatl (v3): City on the Lake |
| [Babylon](#babylon) | **Astronomical Diaries**<br>A science civilization that piles up records. The earlier a library is built, the more research it gives as the eras pass. | Hammurabi: Law Code |
| [Byzantium](#byzantium) | **Taxis, Theme System**<br>The buildings of faith are the strength of the army, and fields and forts hold the border. The more religious buildings, the stronger the troops. | Justinian I: Hagia Sophia |
| [Carthage](#carthage) | **Mercenaries**<br>A merchant state that buys its army. The treasury turns into ready troops with experience. | Hannibal: Crossing the Alps, Italian Campaign<br>Dido (v3): Oxhide |
| [Celtia](#celtia) | **Druid Forest**<br>Living with the forest. The more forest you keep, the more happiness and military strength. | Brennus: Vae Victis<br>Boudica: Queen of Revenge<br>Medb (v3): Cattle Raid of Cooley |
| [China](#china) | **Hundred Schools**<br>Which thinker goes to which city shapes the state. Planning the combination is a pleasure no other civilization offers. | Qin Shi Huang: Corvee<br>Mao Zedong: Great Leap Forward<br>Duke of Zhou (v3): Enfeoffment |
| [Egypt](#egypt) | **Gift of the Nile**<br>The only civilization that can make rivers. Dig canals into the desert and spread a new Nile with your own hands. | Hatshepsut: Expedition to Punt<br>Ramesses II: My Name Is Ozymandias |
| [England](#england) | **The Empire on which the Sun Never Sets**<br>A sea empire at its best beyond the sea. Strong expeditions, carried by a fleet that is fast and cheap. | Elizabeth: Letters of Marque<br>Victoria: Great Exhibition<br>Churchill: Never Surrender<br>William III (v3): Bank of England<br>Oliver Cromwell (v4): New Model Army, Navigation Acts |
| [Ethiopia](#ethiopia) | **Highland Kingdom, Periplus of the Erythraean Sea**<br>Every city on a hill, and a share in gold and resources of the trade between the others who have open borders with you. | Zara Yaqob: King of Faith |
| [France](#france) | **Revolution**<br>Changing civics pays. The price of anarchy becomes a golden age, and the defense holds during it. | Louis XIV: Sun King<br>Napoleon: Grande Armee<br>De Gaulle: Resistance |
| [Germany](#germany) | **Industrialization, Ruhr Industrial Region**<br>Strategic resources become industry, and railroads bring the production of the whole country together in one city. | Frederick: Miracle of the House of Brandenburg<br>Bismarck: Blood and Iron |
| [Greece](#greece) | **Agora**<br>Specialist cities are one step stronger. Settling great people pays off better. | Alexander: Cosmopolitanism<br>Pericles: Age of Pericles<br>Philip of Macedon (v3): Golden Donkey<br>Heracles (v4): The Twelve Labors |
| [Holy Rome](#holy-rome) | **Imperial Estates**<br>The only civilization that starts with a vassal. Play the emperor who holds the princes together. | Charlemagne: Twelve Paladins<br>Frederick II: Stupor Mundi<br>Charles V (v3): Personal Union |
| [Inca](#inca) | **People of the Andes**<br>Peaks, which nobody uses, become tiles to work. The more mountainous the land, the better. | Huayna Capac: Qhapaq Nan<br>Pachacuti: Tawantinsuyu |
| [India](#india) | **Many Faiths**<br>All religions are welcome. The more religions a city has, the richer it is. | Asoka: Edicts of Dhamma<br>Gandhi: Satyagraha |
| [Japan](#japan) | **Bushido, Kokudaka**<br>Foot soldiers who fight at full strength when damaged, fed with rice: surplus food builds them, and their upkeep is low. | Tokugawa: Sakoku<br>Hideyoshi: Tenkabito<br>Hojo Tokimune (v3): Divine Wind<br>Oda Nobunaga (v3): Burning of Mount Hiei |
| [Khmer](#khmer) | **Hydraulic City**<br>A people who master the water to feed themselves. Ring the capital with farms before Civil Service, and work one tile more than the population in every city. | Suryavarman II: Works of the God-King |
| [Korea](#korea) | **Yangban**<br>Specialists without buildings. An economy of great people and specialists from the start. | Wang Kon: Unification of the Later Three Kingdoms<br>Sejong the Great (v3): Hall of Worthies |
| [Mali](#mali) | **Trans-Saharan Trade**<br>Desert makes wealth. Desert cities that others avoid become rich centers of trade. | Mansa Musa: Golden Pilgrimage |
| [Maya](#maya) | **Long Count**<br>Great people appear at the turns of the calendar. Reaching Theology before the next turning year is a research goal no other civilization has. | Pacal II: Dense City-States |
| [Mongolia](#mongolia) | **Horse People**<br>The more horses, the stronger the cavalry. You can also chase famous horses across the steppe. | Genghis Khan: Unity of the Steppe<br>Kublai Khan: Great Yuan Ulus |
| [Sioux](#sioux) | **Counting Coup**<br>Cavalry that strikes and rides away on flat land. It survives attacks that it would lose, and learns from each of them. | Sitting Bull: Defense of the Black Hills |
| [Netherlands](#netherlands) | **East India Company**<br>Trading with the world through corporations. Spread corporations early, across closed borders. | Willem van Oranje: Dutch Water Line<br>Hugo Grotius (v3): Law of War and Peace |
| [Ottomans](#ottomans) | **Devshirme**<br>Soldiers gathered from conquered lands. Cities with many religions swell the army. | Mehmed II: Siege of Constantinople<br>Suleiman: Kanuni |
| [Persia](#persia) | **Golden Empire**<br>Golden ages as a weapon. Every golden age sends in a fast and strong army. | Cyrus: King of the Four Quarters<br>Darius I: Daric |
| [Portugal](#portugal) | **Age of Discovery**<br>Just finding the lands beyond the sea pays. Exploration itself is income. | Joao II: Explorer King<br>Henry the Navigator (v3): Beyond the Cape |
| [Rome](#rome) | **Appian Way**<br>All roads lead to Rome. Founding cities builds the road network, and the army moves fast across the country. | Julius Caesar: Veni, Vidi, Vici<br>Augustus Caesar: The Glory of Rome<br>Nerva (v3, the Five Good Emperors): Alimenta |
| [Russia](#russia) | **Vast Land**<br>Cold land becomes strength. Fewer but larger cities with wide areas. | Peter: Grand Embassy<br>Catherine: Enlightened Absolutism<br>Stalin: NKVD |
| [Spain](#spain) | **New World Exploration**<br>A civilization that grows by colonizing a new continent. Cities beyond the sea start already grown. | Isabella: Reconquista<br>Charles I (v3): Personal Union<br>Philip II (v3): The World Is Not Enough |
| [Sumeria](#sumeria) | **Between the Rivers**<br>Land between rivers grows rich. Strong in a land of many rivers like Mesopotamia. | Gilgamesh: Walls of Uruk<br>Ziusudra (v3): Shore of Dilmun |
| [Vikings](#vikings) | **Longship**<br>Raiding inland up the rivers. Mobility with no border between sea and land. | Ragnar: Raiding<br>Erik the Red (v3): Greenland |
| [Zululand](#zululand) | **Amabutho**<br>People become soldiers fast. Regiments of warriors go out one after another, without waiting for Nationalism. | Shaka: Horns of the Buffalo |
| [Vatican](#vatican-new-civilization) *(new)* | **Holy See**<br>A country of a single city. With a wide city area and stacked resources, make that one city as great as you can. | Innocent III: Plenitude of Power |
| [Huns](#huns-new-civilization) *(new)* | **Great Migration**<br>A people who eat the land and move on. Moving and plundering form one cycle, so the game plays nothing like a settled civilization. | Attila: Scourge of God |
| [Hawaii](#hawaii-new-civilization) *(new)* | **Wayfinding**<br>The only civilization that starts at sea. Choose your first landfall, and exploration itself becomes research and gold. | Kamehameha I: Law of the Splintered Paddle<br>Maui (v3): Fishhook of the Gods |
| [Vandals](#vandals-new-civilization) *(new)* | **Lord of the Barbarians**<br>A kingdom that commands the barbarians. What threatens others is here reinforcement and income. | Gaiseric: Sack of Rome |
| [Mapuche](#mapuche-new-civilization) *(new, v3)* | **Arauco Resistance**<br>The further behind, the stronger. Even a great power with better technology finds an equal here. | Lautaro: Learn from the Enemy |
| [Iroquois](#iroquois-new-civilization) *(new, v3)* | **People of the Forest**<br>Living in the forest without cutting it. Move fast through a forest country without building roads. | Hiawatha: Keeper of the Forest |
| [Brazil](#brazil-new-civilization) *(new, v3)* | **People of the Jungle**<br>The jungle that others avoid becomes the best land. Jungle cities grow without clearing. | Pedro II: Carnival |
| [Venice](#venice-new-civilization) *(new, v3)* | **Rialto**<br>A country that trades in resources and corporations. Sell on what you import, and found corporations without waiting for a great person. | Enrico Dandolo: Fourth Crusade |
| [Austria](#austria-new-civilization) *(new, v3)* | **Tu Felix Austria Nube**<br>More cities without war. Marry into a friendly country, and inherit one of its cities when the term is over. | Maria Theresa: Mother of the Realm |
| [Minoans](#minoans-new-civilization) *(new, v3)* | **Stores of the Palace**<br>One granary for the whole country. Surplus food reaches the hungry cities and the small ones. | Minos: The Labyrinth and the Tribute |
| [Hittites](#hittites-new-civilization) *(new, v3)* | **Secret of Iron**<br>The civilization that holds the key to iron. It goes straight to Iron Working, and everybody else pays twice for it. | Hattusili III: Treaty of Kadesh |
| [Indonesia](#indonesia-new-civilization) *(new, v3)* | **Nusantara**<br>Many islands, one country. Troops cross from one coastal city to another without a ship. | Gajah Mada: Spice Islands |
| [Assyria](#assyria-new-civilization) *(new, v3)* | **Spoils of Clay**<br>The civilization that brings technologies home from the cities it conquers. Its wars are its research. | Tiglath-Pileser III: Provinces of the Empire<br>Ashurbanipal: Siege of Babylon |
| [Ryukyu](#ryukyu-new-civilization) *(new, v3)* | **Bridge of Nations**<br>The civilization that is the vassal of several masters at once. Each new master makes it safer and richer. | Sho Shin: The Aji of Shuri |
| [Florence](#florence) | **City of Flowers**<br>A civilization that stakes everything on one city. One city with 100,000 culture is a Cultural Victory. | Cosimo de' Medici (v4): Medici Bank |
| [Scythia](#scythia) | **Blood Brothers**<br>Riders who win by their number. Mounted units come in pairs, two for the production of one. | Tomyris (v4): Skin of Blood |

<!-- glance:end -->

## America

**Civilization trait: Declaration of Independence** (`TRAIT_DECLARATION_OF_INDEPENDENCE`)
- Effect: you start as the vassal of the AI "Mother Country" (a copy of England, led by the King), far away. The Mother Country demands tribute every 10 turns. If you make peace in the war of independence while you are ahead, you get a golden age; twice as long if you hold cities taken from the Mother Country, three times as long if you eliminate it.
- In short: the only civilization that starts as a colony. Choosing when to break free gives an opening that no other civilization has.

**Washington** (Expansive, Charismatic): **Minutemen** (`TRAIT_MINUTEMEN`)
- Effect: when a war starts, a unit that the city can conscript appears in the capital and in each city of size 3 or more. Land combat units have no penalty for attacking across a river (Crossing of the Delaware). All combat units get +25% strength against a present or former master (Sons of Liberty).
- In short: a defender whose militia appears the moment war is declared. Together with the Declaration of Independence, it is also strong against the old Mother Country.

**Roosevelt** (Industrious, Organized): **Arsenal of Democracy** (`TRAIT_ARSENAL_OF_DEMOCRACY`)
- Effect: the action "Lend-Lease" sends a military unit in one of your cities to the capital of a civilization with Open Borders (teammates and your vassals need none). You get 50% of its production cost as research and 25% as gold, and the attitude of the receiver goes up.
- In short: export your weapons without fighting, a diplomatic tool found nowhere else. Industrial power becomes research and friendship.

**Lincoln** (Philosophical, Charismatic): **Emancipation** (`TRAIT_EMANCIPATION`)
- Effect: cannot adopt the civic Slavery (v3). In return, Emancipation can be adopted from the start of the game, without Democracy (v3), and changing to it causes no anarchy. With Liberalism, +1 free specialist in all cities.
- In short: a leader who builds a country without slave labor. Emancipation turns cottages into towns early, and Liberalism adds specialists.

**Kennedy** (Charismatic, Maritime): **New Frontier** (`TRAIT_NEW_FRONTIER`)
- Effect: technologies that no civilization you have met has yet cost 15% less research. +50% production of spaceship parts, 25% fewer turns until arrival, and +10 success rate.
- In short: the leader who studies the unknown cheaply. From the race for first technologies to the space race, aim where nobody has gone.

## Arabia

**Civilization trait: Last Prophet** (`TRAIT_LAST_PROPHET`)
- Effect: when other civilizations found religions and only one religion is left, you get its technology for free and found it, with a Great Prophet in the holy city. Starts near desert and oases.
- In short: the prophet who comes last. Even if you lose the race for religions, the last one is yours, so you need not rush.

**Saladin** (Protective, Spiritual): **Coexistence** (`TRAIT_COEXISTENCE`)
- Effect: a city you conquer loses no population, keeps its buildings more often (+50%), gets your state religion, and gets a temple.
- In short: a tolerant conqueror who can use a captured city at once. Much less cleanup after a conquest than for anyone else.

**Harun al-Rashid** (Maritime, Creative): **One Thousand and One Nights** (`TRAIT_THOUSAND_AND_ONE_NIGHTS`)
- Effect: random events happen 150% more often, and bad events are less likely (barbarian uprisings are not stopped). Building the unique building One Thousand and One Nights (replaces the National Epic) gives the trait Scheherazade: events happen another +150% more often, and any event can be made a dream so that nothing happens. Once it is built, the unique event chains of Aladdin, Sindbad, Ali Baba and the Fisherman and the Genie begin one by one, and when all four are over comes the thousand and first night. The stories bring gems with a mine, a world wonder finished in a night, the map of an unknown land and more. Sindbad gains more with every voyage, but from the third one on his ship can be wrecked.
- In short: a caliph whom stories find one after another. After the book is built, the choices read like a series of tales.

## Aztec

**Civilization trait: Human Sacrifice** (`TRAIT_HUMAN_SACRIFICE`)
- Effect: the worker is replaced by the unique unit Macehualli, which finishes its jobs at once (forced labor). A Macehualli can be sacrificed in a city to hurry production, to make culture, or for gold in a foreign city. The start position tends to be near a lake, and if there are fewer than 2 lake tiles in its city radius at the start of the game, the missing ones become lakes (v3).
- In short: workers used up like small great people. Fast terraforming and an economy that turns people into resources.

**Montezuma** (Aggressive, Spiritual): **Flower War** (`TRAIT_FLOWER_WAR`)
- Effect: a land unit that defeats an enemy captures it as a worker with a 25% chance.
- In short: war is a source of labor. The captives work in place of the Macehualli, so the battlefield feeds the Aztec economy.

**Itzcoatl** (Imperialistic, Agricultural; v3): **City on the Lake** (`TRAIT_LAKE_CAPITAL`)
- Effect: citizens can work water tiles from the start, without Fishing. +1 food and +1 production on lake tiles. With Construction, workers can build the unique improvement Chinampa on lakes only (+1 food, +1 production, and land units can walk on it).
- In short: a king who turns lakes into fields and roads. The Macehualli fill a lake from the shore at once, and a city beside it grows on tiles of 4 food and 2 production. Everything depends on holding land with lakes.

## Babylon

**Civilization trait: Astronomical Diaries** (`TRAIT_ASTRONOMICAL_DIARIES`, v3)
- Effect: a library gives +2 research for each new era since it was built (one built in the Ancient era gives +4 in the Medieval era and +6 in the Renaissance).
- In short: a science civilization that piles up records. Build libraries early in many cities and keep them safe.

**Hammurabi** (Organized, Aggressive): **Law Code** (`TRAIT_LAW_CODE`)
- Effect: two civics at the same time in the Legal option.
- In short: the only leader who can run two civics of the Legal category together, for example Bureaucracy with Vassalage or with Nationhood. It changes how the civics are put together.

## Byzantium

**Civilization trait: Taxis** (`TRAIT_RANKS`)
- Effect: all combat units except air units get +2% strength for each monastery of the state religion, +3% for each temple, +5% for each cathedral and +10% for the holy city (at most +50%). A unique espionage mission, Smuggle Silkworm Eggs: after Calendar, a spy on a tile with a calendar resource (silk, spices, dye and so on) in another civilization's territory adds one of that resource to your capital, if you do not have it yourself (v3).
- In short: the buildings of faith are the strength of the army. The more religious buildings, the stronger the troops.

**Civilization trait: Theme System** (`TRAIT_THEMATA`; v3)
- Effect: builds the unique improvement Thema Fort in place of the fort. Your units within 2 tiles get +25% defense and +10% healing, and the fort itself sees 2 tiles far. +1 commerce for each farm next to it. Only one fort in the area of a city.
- Unique unit: **Stratiotes** (replaces the Worker; a worker that can defend itself, with a strength of 3, 4, 6, 9, 14, 20 and 24 by era, from Ancient to Future. It cannot attack outside your borders. When an enemy comes near, the AI's Stratiotes and automated ones withdraw into a Thema Fort)
- In short: a civilization that holds the border with fields and forts. Each city has one fort: put it where you need the defense, or in the middle of the farms, where it pays.

**Justinian I** (Spiritual, Imperialistic): **Hagia Sophia** (`TRAIT_HAGIA_SOPHIA`)
- Effect: founding a religion gives 2 missionaries; building a monastery by production gives 1 missionary. Monasteries never become obsolete. +100% production of cathedrals.
- In short: an emperor who spreads his religion fast. Monasteries that never become obsolete keep the Taxis strong to the end.

## Carthage

**Civilization trait: Mercenaries** (`TRAIT_MERCENARIES`)
- Effect: units can be bought with gold without Slavery or Universal Suffrage. A unit bought with gold gets +2 experience.
- In short: a merchant state that buys its army. The treasury turns into ready troops with experience.

**Hannibal** (Financial, Charismatic): **Crossing the Alps** (`TRAIT_ALPS`)
- Effect: land units can enter peaks (20% damage for ending a turn there). +50% strength when attacking from a peak. +10 healing in enemy territory.
- In short: the "walls" of the map become roads. A surprise attack across the mountains is something nobody else can do.

**Hannibal**'s second unique trait: **Italian Campaign** (`TRAIT_ITALIAN_CAMPAIGN`)
- Effect: +1 experience from combat outside your territory. Archery, mounted and melee units can upgrade anywhere, at 25% lower cost. Upgrading keeps their moves, works without moves, and does not cut their experience.
- In short: a general who renews his army in enemy land. The expedition becomes an army of the next era without going home.

**Dido** (Financial, Maritime; v3): **Oxhide** (`TRAIT_OXHIDE`)
- Effect: can found cities in the territory of other civilizations (in peace this needs open borders). New cities start with Fledgling culture, so their borders are wide from the start. +25% production of units that are not military: settlers, workers, missionaries, spies and so on.
- In short: a queen who opens towns on the land of others. When there is no free land left, she can still found cities inside a neighbor. The tiles around them go to the stronger culture, so choose the place well and push.

## Celtia

**Civilization trait: Druid Forest** (`TRAIT_DRUID_FOREST`)
- Effect: +1 happiness for each forest in the area of a city. +20 healing in forests. Land units move double in forests and get +25% defense there. Starts near forests.
- In short: living with the forest. The more forest you keep, the more happiness and military strength.

**Brennus** (Spiritual, Charismatic): **Vae Victis** (`TRAIT_VAE_VICTIS`)
- Effect: defeating an enemy unit takes 5% of its owner's treasury and gives gold equal to 200% of the strength of the defeated unit.
- In short: a raider paid by every battle. The more you win, the more the war pays for itself.

**Boudica** (Charismatic, Aggressive): **Queen of Revenge** (`TRAIT_REVENGE_QUEEN`)
- Effect: no unhappiness from war weariness. +25% strength against a civilization that has ever conquered one of your cities, and more strength from the war weariness against that enemy (at most +50%).
- In short: a queen who grows stronger by losing. A rare kind of military trait, made for comebacks.

**Medb** (Financial, Expansive; v3): **Cattle Raid of Cooley** (`TRAIT_CATTLE_RAID`)
- Effect: her unique project, The Curse of Macha (requires Polytheism), stops the world for 2 turns at Normal speed (1 at Quick, 3 at Epic, 4 at Marathon). Every civilization except her, her team and her vassals is in anarchy, and neither its units nor the barbarians can move or attack. They still defend and heal. Those at war with her stop twice as long. She has one from the first era, each new era allows one more, and unused ones are kept. The cost starts at 200 and grows by 50% each time. The AI builds it only during a war.
- In short: she takes turns away from her enemies. No counterattack meets the army that has marched in, and no relief reaches the city under siege. Use it early while it is cheap, or save it up and stop the world for several turns in a decisive war.

## China

**Civilization trait: Hundred Schools** (`TRAIT_HUNDRED_SCHOOLS`)
- Effect: can build 7 thinkers (Confucius, Han Feizi, Sun Wu, Mozi, Laozi, Zou Yan, Zhang Yi; one of each in the world; each one raises the cost of the next by 50%). All but Zhang Yi settle in a city and give the effect of their school (one per city). Zhang Yi works as a spy and can make a civilization at war with you make peace.
- In short: which thinker goes to which city shapes the state. Planning the combination is a pleasure no other civilization offers.

**Qin Shi Huang** (Industrious, Protective): **Corvee** (`TRAIT_CORVEE`)
- Effect: wonders can be hurried with population without Slavery, with no extra cost for hurrying a wonder with population. You can build your own copy of each world wonder in the cities of a civilization you have defeated (your vassal, or one you took a city from), for +50% production cost. (The copies were added in v3.)
- In short: an emperor who builds wonders with people. Great works like the Great Wall are finished at once by the force of population. Like the palaces of the defeated states, which he had copied at his capital, the wonders of the others can stand in your country too.

**Mao Zedong** (Expansive, Protective): **Great Leap Forward** (`TRAIT_GREAT_LEAP`)
- Effect: the unique civic Great Leap Forward replaces State Property. It raises the yield of workshops and is not affected by forced civics. While it is adopted: People's Commune (workshops cannot be replaced by other improvements; replacing an improvement with a workshop gives gold and production by the value of the old improvement).
- In short: a planned economy that turns the country into workshops. Every cottage or farm replaced by a workshop pays back, which rewards a bold change.

**Duke of Zhou** (Organized, Agricultural; v3): **Enfeoffment** (`TRAIT_ENFEOFFMENT`)
- Effect: you can choose any city except the capital and make it independent as your vassal, together with your cities within 4 tiles of it. It can be on the landmass of the capital, and there is no limit (the button at the lower right of the domestic advisor). The new country is one of six states of the Zhou lords while it is not in the game yet: Qi under Taigong Wang, Lu under Boqin, Yan under the Duke of Shao, Jin under Shu Yu of Tang, Wey under Kang Shu, or Song under Weizi Qi. From the seventh on, other civilizations take their place. The lords cannot stop being your vassals, and they do not refuse a tribute of resources.
- In short: a ruler who saves maintenance by leaving distant cities to lords. Each vassal also makes the cities that stay happier by 1. How far do you rule yourself, and where do you let others rule?

## Egypt

**Civilization trait: Gift of the Nile** (`TRAIT_NILE`)
- Effect: +1 production on flood plains, and flood plains are not unhealthy. Starts near flood plains. With Engineering, workers can dig canals (rivers) in your territory, on edges joined to a river or a lake; flat desert along a canal becomes flood plains (at most 3 river edges on a tile).
- In short: the only civilization that can make rivers. Dig canals into the desert and spread a new Nile with your own hands.

**Hatshepsut** (Spiritual, Creative): **Expedition to Punt** (`TRAIT_PUNT`)
- Effect: +50% income from foreign trade routes. Trade routes also give food and production (+25%).
- In short: trade routes that make cities grow. The more foreign links, the more food and production, not only commerce.

**Ramesses II** (Spiritual, Industrious): **My Name Is Ozymandias** (`TRAIT_ETERNAL_MONUMENTS`)
- Effect: 13 ancient and medieval world wonders (Stonehenge, the Great Library, the Great Lighthouse, the Colossus, the Parthenon and others) never become obsolete.
- In short: wonders that work forever. The more you build, the larger the lead in the later eras.

## England

**Civilization trait: The Empire on which the Sun Never Sets** (`TRAIT_SUN_NEVER_SETS`)
- Effect: +25% production of ships. Ships get +1 move and Combat I. All combat units except air units get +15% strength overseas (outside the home region).
- In short: a sea empire at its best beyond the sea. Strong expeditions, carried by a fleet that is fast and cheap.

**Elizabeth** (Philosophical, Financial): **Letters of Marque** (`TRAIT_LETTERS_OF_MARQUE`)
- Effect: ocean-going ships (Caravel and later) can hide or show their nationality with an action.
- In short: any warship can become a privateer. Even in peace, you can raid the sea trade of others in disguise.

**Victoria** (Imperialistic, Financial): **Great Exhibition** (`TRAIT_GREAT_EXHIBITION`)
- Effect: a world wonder completed by production gives its city 10 turns of the great person points of the wonder. When the unique project, the Crystal Palace Exhibition (Steam Power, cost 1000), is finished, you get every technology known to 3 civilizations you have met for the rest of the game, and the city gains 100 culture (scaled by game speed) for each of the great people born in the world so far.
- In short: a queen who gathers the technologies and the great minds of the world in London. Wonders bring great people, and in the age of steam the exhibition makes the work of the world your own.

**Churchill** (Charismatic, Protective): **Never Surrender** (`TRAIT_FINEST_HOUR`)
- Effect: +15% production in all cities while at war with a civilization that declared war on you, or while your enemies together have more military power than you (v3). Another +15% while enemy land units are in your territory (v3). Air units get Interception I.
- In short: a country that rises when it is cornered. Its production is at its highest when the homeland is invaded.

**William III** (Organized, Maritime; v3): **Bank of England** (`TRAIT_BANK_OF_ENGLAND`)
- Effect: your treasury can fall below zero without strikes, down to 20 turns of your expenses. There is no interest. You cannot buy anything with borrowed money. Banks (the Stock Exchange) are built twice as fast.
- In short: a king who runs the country on debt. Set gold to 0%, do your research now and pay later. It helps most when a war or a wave of new cities drives up the costs.

**Oliver Cromwell** (Equestrian, Charismatic; v4): **New Model Army** (`TRAIT_NEW_MODEL_ARMY`), **Navigation Acts** (`TRAIT_NAVIGATION_ACTS`)
- Effect: all combat units get +25% strength against civilizations with Hereditary Rule (not while you have Hereditary Rule too). An AI Cromwell dislikes civilizations with Hereditary Rule and does not adopt it. The cities of civilizations with open borders to England give their foreign trade routes to English cities before those of anyone else, and 25% of the commerce of these routes comes to you as gold every turn (they lose nothing).
- In short: a Lord Protector who hates crowns. Give up the happiness of Hereditary Rule, and your army is stronger than the armies of the kings as long as the world belongs to kings. Open your borders to those you do not fight: the more cities you have, the more of the world's trade comes to England.

## Ethiopia

**Civilization trait: Highland Kingdom** (`TRAIT_HIGHLAND_KINGDOM`)
- Effect: a city you found stands on a plains hill. Starts near hills.
- In short: every city on a hill, and easy to defend.

**Civilization trait: Periplus of the Erythraean Sea** (`TRAIT_PERIPLUS`, v4)
- Effect: each turn you get, as gold, 10% of the commerce of the trade routes between two civilizations that both have open borders with you. The resources those two trade with each other also come to your capital, one of each kind (you cannot sell them on).
- In short: the kingdom of Aksum, between the Red Sea and the Indian Ocean. The fewer wars you have, and the better the others get along, the richer you are.

**Zara Yaqob** (Creative, Organized): **King of Faith** (`TRAIT_KING_OF_FAITH`)
- Effect: new cities get the state religion. When another civilization founds a religion, it spreads to your capital.
- In short: the religions of the world gather in your capital without founding them. Freedom to choose the state religion, and many religions in your cities.

## France

**Civilization trait: Revolution** (`TRAIT_REVOLUTION`)
- Effect: when anarchy ends, a golden age twice as long as the anarchy. During anarchy, all combat units get +25% strength.
- In short: changing civics pays. The price of anarchy becomes a golden age, and the defense holds during it.

**Louis XIV** (Industrious, Creative): **Sun King** (`TRAIT_SUN_KING`)
- Effect: +3 culture in a city for each world wonder in that city. A world wonder completed by production adds 50% of its production cost to the culture of the city. The great people points of all cities go into the great people bar of the capital. (The shared bar was added in v3.)
- In short: wonders make culture, and the talents of the whole country gather at the court. Build a glorious cultural capital like Versailles.

**Napoleon** (Organized, Charismatic): **Grande Armee** (`TRAIT_GRANDE_ARMEE`)
- Effect: all combat units get +20% strength against an AI civilization that is furious with you and +10% against one that is annoyed (at most +60%; the Coalition). Melee, mounted, siege and gunpowder units on the tile of a great general, and the great general, get +1 move.
- In short: an emperor who is stronger the more he is hated. A fast army around the great general breaks the coalition.

**De Gaulle** (Industrious, Charismatic): **Resistance** (`TRAIT_RESISTANCE`)
- Effect: when one of your cities is captured or razed, (population + 2) partisans appear near it. All combat units get +25% when attacking a city taken from its original owner. Liberating a conquered city gives a great general and raises the attitude of the receiver.
- In short: a liberator who starts from defeat. Taking back lost cities and liberating them is rewarded.

## Germany

**Civilization trait: Industrialization** (`TRAIT_INDUSTRIALIZATION`)
- Effect: with iron, +5% production in all cities; with coal, +10%; with oil, +10% (they add up). Starts near iron and coal.
- In short: strategic resources become industry. The more resources you hold, the more the whole country produces.

**Civilization trait: Ruhr Industrial Region** (`TRAIT_RUHR`; v3)
- Effect: with Steel, the unique process Ruhr Industrial Region sends 50% of a city's production to another city in the same trade network. With Railroad, it sends 100%. You choose the city that receives when you choose the process.
- In short: the production of the whole country can be brought together in one city, to hurry a wonder or to hold a city at the front.

**Frederick** (Philosophical, Organized): **Miracle of the House of Brandenburg** (`TRAIT_BRANDENBURG_MIRACLE`)
- Effect: all combat units get +20% strength against a civilization with more military power.
- In short: a king who is at his best against great powers, in wars where he is outnumbered.

**Bismarck** (Expansive, Industrious): **Blood and Iron** (`TRAIT_BLOOD_AND_IRON`)
- Effect: +25% production of gunpowder and armored units. Can sign a Non-Aggression Pact in a trade (for 20 turns neither side can declare war on the other; v3). "Publish the Ems Dispatch" in the talk with an AI leader makes them declare war on you (v3).
- In short: a chancellor who signs pacts with the neighbors and lets the one he has chosen declare war. As the side that was attacked, his defensive pact partners join him.

## Greece

**Civilization trait: Agora** (`TRAIT_AGORA`)
- Effect: specialists yield more: engineers +1 production, priests +1 commerce, scientists +1 research, merchants +1 gold, artists +1 culture and so on. Settled great engineers and great prophets give more.
- In short: specialist cities are one step stronger. Settling great people pays off better.

**Alexander** (Philosophical, Aggressive): **Cosmopolitanism** (`TRAIT_ORIENTALISM`; called Orientalism in 2.0)
- Effect: conquering a city of a civilization, or making it a vassal, lets you build its unique units and unique buildings (vassals and colonies that you set free since 3.0). Since 3.0 uniques of the same kind can be used side by side: a city with an Odeon can also build the Ball Court of the Maya, and has the effects of both.
- In short: a king who takes in the cultures he meets. Wars and vassals both add to what you can build, until the unique buildings of the whole world stand in one city.

**Pericles** (Philosophical, Creative): **Age of Pericles** (`TRAIT_AGE_OF_PERICLES`)
- Effect: golden ages +50% longer. During a golden age, +100% great person points and +25% culture; a great person (not a great general) born during a golden age extends it by 2 turns.
- In short: golden ages that call more golden ages. Great people and golden ages feed each other into a long prosperity.

**Philip of Macedon** (Financial, Equestrian; v3): **Golden Donkey** (`TRAIT_GOLDEN_DONKEY`)
- Effect: a unique espionage mission buys a city of an enemy at war for espionage points, if one of your land units stands next to it (not a capital; the more people and defenders, the higher the price). Your strongest unit there marches in, the garrison has to leave, and the population and the buildings stay. Spearmen, pikemen and phalanxes get the promotion Sarissa: when they defend, +50% strength against attacks on their front (the 3 plots ahead) and -50% against attacks on their back (the 3 plots behind). The front is the direction of the last move, and the promotion has no effect in a city.
- In short: a king who can storm the gate or buy it. The wall of pikes is as strong as your guess where the enemy comes from.

**Heracles** (no basic trait; v4): **The Twelve Labors** (`TRAIT_TWELVE_LABORS`)
- Effect: each labor that he completes gives him a basic trait.

| Labor | What to do | Trait |
|---|---|---|
| The Nemean Lion | Win 3 fights against barbarians (animals count) | Aggressive |
| The Lernaean Hydra | Win 5 fights with archery units | Protective |
| The Ceryneian Hind | Have camps on 2 deer resources in your territory | Industrious |
| The Erymanthian Boar | Have pastures on 2 pig resources in your territory | Organized |
| The Augean Stables | Build an aqueduct in a city by a river | Expansive |
| The Stymphalian Birds | Build a mine on copper | Creative |
| The Cretan Bull | Get a city overseas, or win 3 fights with ships | Maritime |
| The Mares of Diomedes | Win 3 fights against mounted units | Equestrian |
| The Girdle of Hippolyta | Have a unit reach level 5 | Charismatic |
| The Cattle of Geryon | Sail a ship as far from the capital as 60% of the greatest distance on the map | Financial |
| The Apples of the Hesperides | Be the first in the world to get 3 technologies | Philosophical |
| Cerberus | Have 3 religions in one city | Spiritual |

- All twelve labors start a golden age. The text of the trait shows how far each one is, and so does the screen that the button at the top right of the main screen opens.
- In short: a hero who starts with nothing and can end with everything. Look at the resources and the neighbors on the map, and choose which labor comes first.

## Holy Rome

**Civilization trait: Imperial Estates** (`TRAIT_IMPERIAL_ESTATES`)
- Effect: when you found your first city, a civilization of the princes (Neustria, Aquitaine, Burgundy, Lombardy, Saxony or Bavaria) joins nearby as an AI and becomes your vassal by agreement (v3; a member of your team up to 2.0). The prince plays with the AI handicap of Noble at every difficulty and has one random basic trait from its trait Vassal Prince. It leaves only when its attitude falls to Furious.
- In short: the only civilization that starts with a vassal. Play the emperor who holds the princes together.

**Charlemagne** (Imperialistic, Protective): **Twelve Paladins** (`TRAIT_TWELVE_PALADINS`)
- Effect: paladins (12 names) are born in place of great generals. They start with 30 experience, the Great General promotion and Valor (experience every turn), and can upgrade for free to any land military unit, keeping their name and experience.
- In short: great people who fight on the front line as heroes. Named knights keep fighting through the eras.

**Frederick II** (Philosophical, Maritime): **Stupor Mundi** (`TRAIT_STUPOR_MUNDI`)
- Effect: you can research technologies up to one era ahead of your present era without their prerequisites.
- In short: an emperor who reaches ahead out of order. Each technology of the next era carries him further still.

**Charles V** (no basic trait; v3): **Personal Union** (`TRAIT_PERSONAL_UNION_SPAIN`)
- Effect: the other side of the Personal Union of Charles I of Spain. When you found your first city, the Spain of Charles I joins the game 6 to 10 tiles away as a member of your team. The turns, the research, the treasury and the resources work as for Charles I. The Holy Roman Empire has its prince, as its civilization trait says.
- In short: the union seen from the Empire. You start with a prince at your side, and Spain joins him.

## Inca

**Civilization trait: People of the Andes** (`TRAIT_ANDES`)
- Effect: +1 food on hills. +2 food and +1 production on peaks, and +1 commerce on peaks for each era. Starts near hills and peaks.
- In short: peaks, which nobody uses, become tiles to work. The more mountainous the land, the better.

**Huayna Capac** (Industrious, Financial): **Qhapaq Nan** (`TRAIT_QHAPAQ_NAN`)
- Effect: hills and peaks join the trade network. Hills that become your territory get a road. Land units can pass the peaks of your territory. Land non-combat units get Guerrilla II.
- In short: an emperor who joins the country by mountain roads. With People of the Andes, the mountains become the backbone of the state.

**Pachacuti** (Organized, Protective): **Tawantinsuyu** (`TRAIT_TAWANTINSUYU`)
- Effect: workers build 50% faster, captured cities stay in revolt 50% shorter, and each founded city gets a worker. Unique improvements: Andenes (terraces on irrigable hill tiles, with food that grows with adjacent peaks) and Tunnel (with two or more entrances on a mountain range, land units can pass through it, and the trade network connects).
- In short: a founder who turns mountains into fields and roads. With the peak yields of People of the Andes, the mountain ranges themselves become the country.

## India

**Civilization trait: Many Faiths** (`TRAIT_MULTI_RELIGION`)
- Effect: for each religion in a city, +1 happiness, +1 culture and +5% research. Missionaries do not need a monastery.
- In short: all religions are welcome. The more religions a city has, the richer it is.

**Asoka** (Spiritual, Organized): **Edicts of Dhamma** (`TRAIT_DHAMMA`)
- Effect: +1 experience for units built in a city for each religion in the city. When all wars end, Rule of Dhamma for 20 turns (+1 happiness, +50% culture).
- In short: a king who honors peace after war. Cities with many religions train good soldiers, and a cultural age follows a war.

**Gandhi** (Spiritual, Philosophical): **Satyagraha** (`TRAIT_SATYAGRAHA`)
- Effect: +100% war weariness for enemies. +10% great person points for each religion in a city. The attitude of the other civilizations toward a civilization that declared war on Gandhi is -2 (while that war lasts).
- In short: winning a war without fighting. An attacker suffers both at home and abroad.

## Japan

**Civilization trait: Bushido** (`TRAIT_BUSHIDO`)
- Effect: melee and gunpowder units fight at full strength when damaged (since v3; all combat units except air units until 2.0).
- In short: Bushido of Civ5. From the Samurai to the Infantry, damaged units fight at full strength, so the army is strong in long campaigns.

**Civilization trait: Kokudaka** (`TRAIT_KOKUDAKA`, v3)
- Effect: while a city builds a military unit, its surplus food also becomes production (1 food is 1 production, without the production modifiers). The city does not grow meanwhile. Units equal to 20% of the total population cost no upkeep.
- In short: soldiers levied by the rice harvest. A city with much food becomes a place to raise troops, and a larger country feeds more of them.

**Tokugawa** (Protective, Aggressive): **Sakoku** (`TRAIT_SAKOKU`)
- Effect: the unique civic Sakoku replaces Mercantilism. Besides the effects of Mercantilism, units of other civilizations cannot enter your territory even with open borders, and your territory turns back to unexplored on the maps of others when they cannot see it.
- In short: a shogun who closes the country and makes it strong inside. Others cannot see your country and seldom choose it as a target.

**Hideyoshi** (Charismatic, Creative): **Tenkabito** (`TRAIT_TENKABITO`)
- Effect: melee and gunpowder units build roads and the unique improvement Overnight Castle as fast as workers. The castle replaces the fort, can also be built in enemy territory, and gives your units on it defense and healing. When a war begins (whoever declares it), Great Return March gives land units +1 moves for 5 turns.
- In short: build castles and roads on the battlefield, and race back the moment war begins. A leader who remakes the ground, attacking or defending.

**Hojo Tokimune** (Spiritual, Organized; v3): **Divine Wind** (`TRAIT_DIVINE_WIND`)
- Effect: all combat units get the promotion Coastal Guard: +15% strength on land that touches the sea, and for ships in coastal waters. In a war that others declared on you, a Typhoon appears beside an enemy fleet in your waters, if the fleet has 3 units or more with its cargo (for 3 turns, at most 2 times in each war). The Typhoon follows the enemy ships on its own and deals about 30 damage each turn to all enemies on the tiles beside it. You cannot give it orders.
- In short: a regent who has the sea on his side. Enemies who come by ship are battered, cargo and all, before they land. In a war you started yourself, no wind blows.

**Oda Nobunaga** (Aggressive, Financial; v3): **Burning of Mount Hiei** (`TRAIT_BURNING_OF_HIEI`)
- Effect: when he conquers a holy city, he can erase its religion from the world (a human player chooses, the AI always does it). The religion leaves every city, its temples, monasteries, cathedrals, shrine and missionaries are lost, and so is the Apostolic Palace if it belongs to the religion. It is never founded again. +10 gold for each building destroyed (depends on the game speed). Civilizations with this state religion fall into anarchy for 1 turn, and their attitude to him stays 3 points worse. The unique project Burn the Holy City does the same to the religion of a holy city he already owns. He can never have a state religion himself.
- In short: he takes religions out of the game. Alliances of faith, the income of a shrine and the Apostolic Palace all end with the fall of one holy city. What to spare, and who will hate you for it, is up to you.

## Khmer

**Civilization trait: Hydraulic City** (`TRAIT_HYDRAULIC_CITY`, v3)
- Effect: the city tile of the capital and the eight tiles next to it have fresh water, even without a river or a lake. Every city has one Free Citizen beyond its population, who works a farm or a tile without an improvement. Free Citizens eat no food and cause no unhappiness or unhealthiness.
- In short: a people who master the water to feed themselves. Ring the capital with farms before Civil Service, and work one tile more than the population in every city.

**Suryavarman II** (Expansive, Agricultural): **Works of the God-King** (`TRAIT_GOD_KING_WORKS`, v3)
- Effect: while a city builds a world wonder, its surplus food also becomes production (1 food is 1 production, without the production modifiers). The city does not grow meanwhile, as when it builds a settler.
- In short: a king who raises wonders with the food his people do not need. A city that builds one does not grow, so build them in cities that are already large.

## Korea

**Civilization trait: Yangban** (`TRAIT_YANGBAN`)
- Effect: +1 slot of every specialist in all cities. With Education, the specialist slots have no limit.
- In short: specialists without buildings. An economy of great people and specialists from the start.

**Wang Kon** (Financial, Protective): **Unification of the Later Three Kingdoms** (`TRAIT_LATER_THREE_KINGDOMS`)
- Effect: up to 3 Forbidden Palaces. +100% production of the Forbidden Palace in a city that was the capital of another civilization. 50% of the culture of other civilizations in a conquered city becomes yours.
- In short: a king who makes the capitals he conquers into his second capitals. A large country ruled from several centers.

**Sejong the Great** (Creative, Agricultural; v3): **Hall of Worthies** (`TRAIT_HALL_OF_WORTHIES`)
- Effect: each settled great person gives +3 great people points of its own kind (Great Spies and Great Military Instructors too). With Paper comes Hunminjeongeum: +0.2 research for each population in all cities.
- In short: a king whose scholars attract more scholars. Use a great person at once, or settle it in a city and let it call the next one. With the specialists of the Yangban, a city of great people grows early.

## Mali

**Civilization trait: Trans-Saharan Trade** (`TRAIT_TRANS_SAHARAN`)
- Effect: in all cities, +1 food for each 2 desert tiles in the area of the city, and +1 commerce for each desert tile. Desert joins the trade network. Starts near rivers and desert.
- In short: desert makes wealth. Desert cities that others avoid become rich centers of trade.

**Mansa Musa** (Spiritual, Financial): **Golden Pilgrimage** (`TRAIT_GOLDEN_PILGRIMAGE`)
- Effect: buildings can be bought with gold without Universal Suffrage. The Wangara Trader (3 moves, 1.5 times the gold of a trade mission) replaces the Great Merchant.
- In short: a king who builds his country with gold. A rich treasury turns straight into buildings.

## Maya

**Civilization trait: Long Count** (`TRAIT_LONG_COUNT`)
- Effect: when a cycle of the Maya Long Count (394 years) ends (AD 436, 830, 1224, 1618, 2012 and so on) and you have Theology, choose a great person who appears in the capital (no great people for the years before Theology). A great person once chosen cannot be chosen again until all have been chosen. With Theology, the date at the top right changes to the Long Count.
- In short: great people appear at the turns of the calendar. Reaching Theology before the next turning year is a research goal no other civilization has.

**Pacal II** (Financial, Expansive): **Dense City-States** (`TRAIT_CITY_STATES`)
- Effect: cities can be one tile closer to each other. +1 research and +1 culture for each of your other cities within 3 tiles (double in the capital). +1 gold for each 2 spare health.
- In short: the denser the cities, the stronger. It recreates the Maya, who thrived as a chain of small city-states.

## Mongolia

**Civilization trait: Horse People** (`TRAIT_HORSE_PEOPLE`)
- Effect: +1 food on pastures. Mounted units get +2 experience and +10% strength for each horse in the trade network of the capital (at most +50%). Horses are visible from the start, and the start is near horses. The map has the wandering resource "Famous Horse", which becomes a horse when you catch it.
- In short: the more horses, the stronger the cavalry. You can also chase famous horses across the steppe.

**Genghis Khan** (Aggressive, Imperialistic): **Unity of the Steppe** (`TRAIT_STEPPE_UNITY`)
- Effect: land combat units (scouts too) get +25% strength against barbarians, and a defeated barbarian (not an animal) joins you with a chance of 50%. With Horseback Riding, you see the barbarian units. With Feudalism, you can demand that an AI civilization capitulates before any war (its attitude does not matter, only the difference in power). (Changed in v3; up to 2.0 he was at peace with the barbarians.)
- In short: a conqueror who wins the tribes of the steppe by fighting them. The army grows the more you ride into barbarian land, and after Feudalism weak neighbors submit without a fight.

**Kublai Khan** (Aggressive, Creative): **Great Yuan Ulus** (`TRAIT_YUAN_ULUS`)
- Effect: +1 trade route in all cities. Capturing the capital of an enemy in a war gives one of its leader's basic traits; eliminating a civilization gives all of them.
- In short: a great empire that takes in the strengths of the nations it conquers. The leader himself grows with every war.

## Sioux

This is the Native America of 2.0 (renamed in v3; the People of the Forest and the Keeper of the Forest moved to the new civilization of the Iroquois).

**Civilization trait: Counting Coup** (`TRAIT_COUNTING_COUP`, v3)
- Effect: mounted units and helicopters get +25% withdrawal chance when they attack an enemy on flat land (tiles without forest or jungle, and cities on flat land), up to 90% in all. A withdrawal gives 3 experience (normally 1). -20% strength when they attack or defend on hills. Horseback Riding gives 1 horse. Starts near plains and horses.
- In short: cavalry that strikes and rides away on flat land. A "coup" is the honor of touching an enemy and coming back alive, higher than killing him. The riders survive attacks that they would lose, and learn from each of them.

**Sitting Bull** (Philosophical, Protective): **Defense of the Black Hills** (`TRAIT_BLACK_HILLS`, v3)
- Effect: land combat units get +20% strength in your own territory, when they attack and when they defend.
- In short: a chief who does not give up his land. Fight the invaders inside your borders, and attack with the riders on the plains.

## Netherlands

**Civilization trait: East India Company** (`TRAIT_VOC`)
- Effect: can found the unique corporation East India Company. Corporations spread +50% faster. Executives can enter foreign territory without open borders. Founding a corporation gives 3 executives in the headquarters.
- In short: trading with the world through corporations. Spread corporations early, across closed borders.

**Willem van Oranje** (Creative, Financial): **Dutch Water Line** (`TRAIT_RELIEF_OF_LEIDEN`)
- Effect: in your territory, enemy land units pay +1 move per tile, and enemy units lose 10% of their HP each turn (down to 50%).
- In short: the land itself is a fortress. Invaders grow weaker the further they go.

**Hugo Grotius** (Philosophical, Maritime; v3): **Law of War and Peace** (`TRAIT_LAW_OF_WAR_AND_PEACE`)
- Effect: in a war against an enemy you have a cause against (a just war), all combat units get +10% strength for each cause (up to +30%), the war brings no unhappiness from war weariness, and the friends of the enemy do not mind your declaration. The causes are defense (they declared the war), recovery (they hold a city that was yours) and punishment (they declared a war on another civilization). Once you have met every living civilization, you can build the Peace Palace, a world wonder. The owner of its city is the chair of the International Congress and can propose about every 10 turns to make or to repeal one of nine laws, such as Freedom of the Seas, the Renunciation of War or the Ban on Espionage. A law that passes binds every civilization, the chair included.
- In short: a lawyer who chooses his reasons to fight, and in the end rewrites the rules of the world. Keep what you are good at and forbid what the others are good at, at the right moment.

## Ottomans

**Civilization trait: Devshirme** (`TRAIT_DEVSHIRME`)
- Effect: conquering a city gives a unit that the city can conscript, and one more for each religion in it other than your state religion.
- In short: soldiers gathered from conquered lands. Cities with many religions swell the army.

**Mehmed II** (Expansive, Organized): **Siege of Constantinople** (`TRAIT_OVERLAND_FLEET`)
- Effect: ships can enter forts and cities that do not touch water (the fleet over the hills). Siege units get City Raider I.
- In short: a conqueror who carries his fleet over land. Forts become canals and open sea routes no one else has.

**Suleiman** (Imperialistic, Philosophical): **Kanuni** (`TRAIT_SINAN`)
- Effect: +100% great engineer points. Your cities never revolt or flip. No unhappiness from foreign culture. With Civil Service the vizier Ibrahim appears in your capital (v4; from the start in a game that begins in the Renaissance or later).
- Ibrahim (v4): a unit that nobody sees and that cannot fight. He can enter the cities of everybody, and his titles work only **while he stays in a city**. He gains experience with time, and each level gives one title.
	- In your own cities: Pasha (+20% production of military units in the city), Head Falconer (+10% strength for your units within 2 tiles)
	- In the capital of a civilization at peace with you: Capou Agha (+1 attitude every 10 turns, up to +3; it fades little by little when he has left), Khass-Odabashi (shows its war plans and the hidden parts of its attitude; also in the capital of an enemy)
	- In the cities of an enemy at war: Serasker (+10% strength when you attack the city), Grand Vizier (in the capital: the enemy never refuses to talk)
- In short: the lawgiver who keeps a multinational empire stable, and his right hand. Let the vizier work at home or send him to the court of another ruler, as the situation asks.

## Persia

**Civilization trait: Golden Empire** (`TRAIT_GOLDEN_EMPIRE`)
- Effect: a golden age needs one great person fewer, and great generals can start one. During a golden age, land units get +1 move and +10% strength, +20% against enemies not in a golden age.
- In short: golden ages as a weapon. Every golden age sends in a fast and strong army.

**Cyrus** (Charismatic, Imperialistic): **King of the Four Quarters** (`TRAIT_FOUR_QUARTERS`)
- Effect: capturing a city (not a barbarian one) starts a golden age of half the usual length (or extends one in progress). Eliminating a civilization starts one of the usual length.
- In short: conquest calls golden ages. With the Golden Empire, the attack keeps growing stronger.

**Darius I** (Organized, Financial): **Daric** (`TRAIT_DARIC`)
- Effect: AI cities can be bought with gold in deals. The AI values your gold 25% more. -50% inflation.
- In short: a king who grows his country with gold instead of war. A rich treasury becomes land.

## Portugal

**Civilization trait: Age of Discovery** (`TRAIT_AGE_OF_DISCOVERY`)
- Effect: for each overseas land tile seen for the first time in a turn, +1 gold and +1 research in the Old World, +2 and +2 in the New World. Every land that is not joined to the land of your capital counts as overseas, even an island of an archipelago with only shallow sea in between. Ships get Sentry.
- In short: just finding the lands beyond the sea pays. Exploration itself is income.

**Joao II** (Imperialistic, Expansive): **Explorer King** (`TRAIT_EXPLORER_KING`)
- Effect: recon units choose the reward of tribal villages and have Sentry. A Scout when the capital is founded. The unique project Treaty of Tordesillas divides the world into east and west; when another civilization founds a city on your side, you get gold or a technology, or the city gets the Papal Censure (unhappiness).
- In short: the king who decides how the world is divided. Rewards from exploration, and "rights" over the colonies of others.

**Henry the Navigator** (Spiritual, Maritime; v3): **Beyond the Cape** (`TRAIT_BEYOND_THE_CAPE`)
- Effect: each time one of your ships is the first to reach a certain distance from the capital (in % of the greatest distance on the map), you gain an ability for good. Cape Bojador (15%): you can research Optics without its prerequisites. Cape Blanco (25%): ships get +1 move. Cape Verde (35%): +50% yield from trade routes with distant cities. Cape of Good Hope (50%): +1 trade route in coastal cities.
- In short: a prince whose country changes with every voyage. The capes are distances from the capital and not places, so on every map you decide where to sail.

## Rome

**Civilization trait: Appian Way** (`TRAIT_APPIAN_WAY`)
- Effect: -50% move cost on roads in your territory. A city you found starts with a road to the capital if it is within 6 tiles.
- In short: all roads lead to Rome. Founding cities builds the road network, and the army moves fast across the country.

**Julius Caesar** (Organized, Imperialistic): **Veni, Vidi, Vici** (`TRAIT_VENI_VIDI_VICI`)
- Effect: when you conquer a city, the units that attacked it heal.
- In short: a general who goes on to the next city at once. Strong in conquest after conquest.

**Augustus Caesar** (Imperialistic, Industrious): **The Glory of Rome** (`TRAIT_PAX_ROMANA`)
- Effect: +50% production of a building in other cities when the capital already has that building.
- In short: an emperor who builds the country on the model of the capital. Buildings of the capital spread fast to the provinces.

**Nerva** (Expansive; v3): **Alimenta** (`TRAIT_ALIMENTA`)
- Effect: +1 food in cities of size 5 or less. He is the first of the Five Good Emperors: when a new era comes, a unique project adopts the next emperor, who becomes the leader once it is complete. The basic traits stay and one more is added, while the unique trait gives way to that of the new emperor.
- In short: a leader like no other, five emperors who hand on one country. Nerva is weak with his single basic trait, and Marcus Aurelius, the last, has five. The old unique trait goes each time, so choose the moment well.

| Emperor | From (cost) | Added basic trait | Unique trait |
|---|---|---|---|
| Trajan | Classical era (250) | Aggressive | **The Greatest Extent** (`TRAIT_LARGEST_EXTENT`): +100 production in the capital when you conquer a city (scaled by game speed). -50% maintenance from the number of cities. |
| Hadrian | Medieval era (450) | Protective | **Hadrian's Wall** (`TRAIT_HADRIANS_WALL`): a wall stands on your land border. Enemies at war with you and barbarians can enter only through the gates, 1 edge in 4. The wall remains when the next emperor comes. **Hadrian's Aqueduct** (`TRAIT_HADRIANS_AQUEDUCT`): aqueducts reach water up to 4 tiles away. The next two emperors have it too. |
| Antoninus Pius | Renaissance era (750) | Financial | **The Full Treasury** (`TRAIT_FULL_TREASURY`): in peace, 5% interest on your treasury each turn (50 at most). |
| Marcus Aurelius | Industrial era (1150) | Philosophical | **Meditations** (`TRAIT_MEDITATIONS`): at war, +20% research in all cities and -50% war weariness. |

## Russia

**Civilization trait: Vast Land** (`TRAIT_VAST_LAND`)
- Effect: +1 food on tundra and snow. A city whose culture reaches Refined (level 3) gets one more tile of radius.
- In short: cold land becomes strength. Fewer but larger cities with wide areas.

**Peter** (Philosophical, Expansive): **Grand Embassy** (`TRAIT_GRAND_EMBASSY`)
- Effect: -5% research cost for each civilization you have met that knows the technology (at most -40%).
- In short: an emperor who catches up by learning from others. The further behind in a technology, the cheaper it is.

**Catherine** (Creative, Imperialistic): **Enlightened Absolutism** (`TRAIT_ENLIGHTENED_ABSOLUTISM`)
- Effect: great people (Great Artists) can be bought with gold from the great person bar of the city screen. +100% revolt chance in foreign cities where your culture is stronger, and they flip at the first revolt.
- In short: an empress who takes cities by culture. Buy artists with gold and pull the border cities over.

**Stalin** (Industrious, Aggressive): **NKVD** (`TRAIT_CHEKA`; called Cheka in 2.0)
- Effect: +25% espionage points. The unique unit Chekist replaces the Spy. The process "Espionage" (production into espionage points) and the missions to kill or kidnap a great person and to force a civic or a religion are available. Espionage points made before the first contact with another civilization are kept.
- In short: a leader who moves other countries by espionage. With missions no one else can use, he can change the civics and religion of others.

## Spain

**Civilization trait: New World Exploration** (`TRAIT_NEW_WORLD_EXPLORATION`)
- Effect: a city founded overseas or in the New World gets +1 population. A coastal city overseas or in the New World gets a Lighthouse, in the New World also a Harbor. A golden age for the first circumnavigation of the globe.
- In short: a civilization that grows by colonizing a new continent. Cities beyond the sea start already grown.

**Isabella** (Spiritual, Expansive): **Reconquista** (`TRAIT_RECONQUISTA`)
- Effect: all combat units except air units get +25% strength against a civilization with another state religion, and +25% when attacking a city where your state religion is present.
- In short: a queen who fights under the banner of her faith. Strong against unbelievers and in retaking cities of her own faith.

**Charles I** (no basic trait; v3): **Personal Union** (`TRAIT_PERSONAL_UNION`)
- Effect: when you found your first city, the Holy Roman Empire of Charles V joins the game 6 to 10 tiles away as a member of your team. Charles V is the same person, and you play his turn too, right after your own (in multiplayer the AI plays it). The two do their research together, and technologies cost 50% more, as for every team of two. While a trade network connects the two capitals, they also share the treasury and the resources. The Holy Roman Empire has its prince, as its civilization trait says.
- In short: an emperor who plays two civilizations at once, with two turns in every turn. Connect the two capitals first, then let one make gold and the other the army.

**Philip II** (Imperialistic, Maritime; v3): **The World Is Not Enough** (`TRAIT_WORLD_NOT_ENOUGH`)
- Effect: the map is divided into 12 time zones from west to east. The capital gets +5% production and commerce for each time zone in which you have a city. The first time you have a city in all 12, a golden age starts (a zone with fewer than 10 tiles of land counts once one of your ships has entered it, without a city, for the capital bonus too). Select a settler to see the zones as stripes.
- In short: a king who builds an empire on which the sun never sets. What makes the capital strong is how far the cities are spread from west to east, not how many there are.

## Sumeria

**Civilization trait: Between the Rivers** (`TRAIT_MESOPOTAMIA`)
- Effect: the more river edges a tile has, the more it yields (+1 commerce for each edge, +1 food with 3 edges). Starts near rivers.
- In short: land between rivers grows rich. Strong in a land of many rivers like Mesopotamia.

**Gilgamesh** (Protective, Creative): **Walls of Uruk** (`TRAIT_WALLS_OF_URUK`)
- Effect: walls and castles never become obsolete and give +1 happiness each. The culture defense and the building defense of a city are added together.
- In short: a king proud of his walls. The walls serve to the end, for defense and for the happiness of the people.

**Ziusudra** (Spiritual, Agricultural; v3): **Shore of Dilmun** (`TRAIT_SHORE_OF_DILMUN`)
- Effect: in a game with him, every edge of the map is a dead end for everyone else (even a normal map no longer wraps from east to west). Only his units, borders, city tiles and trade routes cross the edges, to the north, south, east and west. His ships can enter ice.
- In short: the king who outlived the flood in a boat and lives at the end of the world. His fleet comes out of a sea that the others take for the end of everything, and they cannot follow it back.

## Vikings

**Civilization trait: Longship** (`TRAIT_LONGSHIP`)
- Effect: work boats, galleys, triremes, caravels, galleons and privateers can sail up rivers and attack land units on river tiles. Land units use no extra moves to embark and disembark. Units aboard a ship that is lost wash ashore nearby or in a city (except when it sinks in the ocean). Starts near rivers.
- In short: raiding inland up the rivers. Mobility with no border between sea and land.

**Ragnar** (Financial, Aggressive): **Raiding** (`TRAIT_RAIDING`)
- Effect: land combat units pillage without using moves, heal when they pillage, and get +1 experience for pillaging an improvement outside your territory.
- In short: a king whose army grows by plunder. Land from the longships and grow stronger while raiding.

**Erik the Red** (Expansive, Maritime; v3): **Greenland** (`TRAIT_GREEN_ISLAND`)
- Effect: when he founds a city, tundra turns into grassland and snow into plains on the city tile and the 8 tiles around it. All land and sea units can cross ice.
- In short: a king who makes his home in the far north that nobody wants. His settlers walk over the ice to the land the others gave up.

## Zululand

**Civilization trait: Amabutho** (`TRAIT_AMABUTHO`)
- Effect: you can draft without a civic, and the draft is much stronger: up to 2 units a turn, half the population cost, easier population and culture conditions, less and shorter unhappiness, and drafted units keep full experience.
- In short: people become soldiers fast. Regiments of warriors go out one after another, without waiting for Nationalism.

**Shaka** (Aggressive, Expansive): **Horns of the Buffalo** (`TRAIT_BULL_HORNS`)
- Effect: land combat units get +1% strength for each friendly unit beside the enemy they attack, and +2% for each one behind it (up to 10 units on a tile).
- In short: a king who surrounds and strikes. Where the troops stand becomes strength, a way of fighting found nowhere else.

## Vatican (new civilization)

- Unique building: **Vatican** (replaces the Apostolic Palace; needs no technology)

**Civilization trait: Holy See** (`TRAIT_HOLY_SEE`)
- Effect: the same as the game option One City Challenge (for the AI too). Founds Christianity in the first city. City radius +2 and culture range +2. The happiness and health of the same resource count up to twice. No limit of national wonders.
- In short: a country of a single city. With a wide city area and stacked resources, make that one city as great as you can.

**Innocent III** (Industrious, Philosophical): **Plenitude of Power** (`TRAIT_PLENITUDO_POTESTATIS`)
- Effect: always the Pope in the resolutions of the Apostolic Palace, with extra votes (20% of all votes) and half the time between resolutions. Can excommunicate civilizations of the same state religion toward which the attitude is Annoyed or worse (anarchy, unhappiness, the hostility of others, the end of deals). Can call a crusade that makes the other members declare war on a heathen (the Pope does not join).
- In short: a pope who holds the resolutions of the faith. With only one city, he fights by moving other nations.

## Huns (new civilization)

- Unique units: **Hunnic Horse Archer** (replaces the horse archer) and **Hunnic Heavy Cavalry** (replaces the knight). The same strength, and they can hide their nationality

**Civilization trait: Great Migration** (`TRAIT_GREAT_MIGRATION`)
- Effect: at most 3 cities. Projects move a city to the adjacent tile (8 directions), and with Sailing, Optics and Astronomy across 1, 2 and 3 water tiles to the land beyond. For each resource it can use, every city gets +0.25 food (grain, livestock, deer, seafood), +0.5 production (mined resources, stone, marble, oil, horses) and +1 commerce (calendar resources, wine, furs, ivory, whales); the totals are rounded up. Twelve improvements such as farms, mines and pastures are unique, with +1 of their main yield. When citizens have worked one for 10 turns, the city absorbs its resource and the land wears out (grassland to plains to desert and so on). No cottages, workshops, windmills, watermills or forest preserves.
- In short: a people who eat the land and move on. Moving and plundering form one cycle, so the game plays nothing like a settled civilization.

**Attila** (Aggressive, Equestrian): **Scourge of God** (`TRAIT_SCOURGE_OF_GOD`)
- Effect: +5% strength for each resource you can use (at most +50%). Mounted units count horses, ivory and iron; melee units copper and iron; armored units and helicopters oil and aluminum.
- In short: looted resources become the strength of the army. The more you gather by raiding and moving, the stronger you are.

## Hawaii (new civilization)

- Unique unit: **Double-Hulled Canoe** (replaces the galley; can enter the ocean)
- Unique building: **Fishpond** (replaces the lighthouse; +2 food for each kind of developed fish, crab or clam in the city area)

**Civilization trait: Wayfinding** (`TRAIT_WAYFINDING`)
- Effect: you start the game on the ocean aboard double-hulled canoes. Discovering water tiles gives +1 research for every 2 tiles and +1 gold and +1 espionage for every 4 (they build up even while you have no city). Espionage from before the first contact is kept too. +1 food on ocean tiles, and trade routes connect across the ocean.
- In short: the only civilization that starts at sea. Choose your first landfall, and exploration itself becomes research and gold.

**Kamehameha I** (Maritime, Expansive): **Law of the Splintered Paddle** (`TRAIT_SPLINTERED_PADDLE`)
- Effect: enemies cannot pillage in your territory (nor can ships destroy your fishing boats). Cities overseas cost 50% less maintenance and get +1 happiness.
- In short: a king who protects his islands by law. Cities on far islands are light to keep and cannot be plundered.

**Maui** (Creative, Maritime; v3): **Fishhook of the Gods** (`TRAIT_FISHHOOK_OF_MAUI`)
- Effect: settlers aboard a ship can found a city on the ocean. The tile rises as an island of plains hills, and the ocean around it becomes coast. Beside each city you found, 2 resources of the sea appear (two of fish, crab and clam), one of them with fishing boats. In return, you cannot found cities on land that does not touch the sea (you may keep inland cities you conquer).
- In short: a demigod who fishes up islands. Even when no good land is left, your country can grow as long as there is sea. Food and trade come easily; production is what you lack.

## Vandals (new civilization)

- Unique unit: **Vandal Fleet** (replaces the galley; carries 4 units)
- Unique building: **Warrior Allotment** (replaces the granary; +1 free unit of upkeep)

**Civilization trait: Lord of the Barbarians** (`TRAIT_BARBARIAN_OVERLORD`)
- Effect: turns on the game option Raging Barbarians. A permanent alliance with the barbarians, and their vision is shared. Captured cities can be handed to them, and their city screens can be viewed. Barbarian units that enter your territory become yours, and barbarians with nothing to attack gather at your nearby cities. You heal in barbarian lands and cities as at home, they get your military technologies, you trade with their cities and use the resources of their lands. +3 gold each turn for every barbarian city.
- In short: a kingdom that commands the barbarians. What threatens others is here reinforcement and income.

**Gaiseric** (Aggressive, Maritime): **Sack of Rome** (`TRAIT_SACK_OF_ROME`)
- Effect: +100% gold from conquering cities and from pillage. Unit upkeep and unit supply costs -50%.
- In short: a king who lives by plunder. Keep the army cheap and pay for war from the cities and lands of the enemy.

## Mapuche (new civilization)

A new civilization of v3.

- Unique unit: **Malon Raider** (replaces the horse archer; +25% strength in foreign territory, and pillaging uses no moves)
- Unique improvement: **Chemamull** (a wooden statue for hills, riversides and forests, with Mysticism, one in the area of each city; it makes culture every turn and gets +1 commerce for each peak or forest next to it)

**Civilization trait: Arauco Resistance** (`TRAIT_ARAUCO_RESISTANCE`)
- Effect: land units get more strength against an opponent with better technology than yours. The bigger the gap, the more (up to +30%).
- In short: the further behind, the stronger. Even a great power with better technology finds an equal here.

**Lautaro** (Protective, Equestrian): **Learn from the Enemy** (`TRAIT_LEARN_FROM_ENEMY`)
- Effect: when a land unit wins a combat, you get 50% of the production cost of the defeated unit as research, and the winner takes over all its experience and promotions. If your unit could be upgraded to the kind of unit it has defeated, it becomes one on the spot.
- In short: the young general who learned to ride from the Spanish and then beat them. Every victory over a stronger enemy closes the gap.

## Iroquois (new civilization)

A new civilization of v3. Its trait and that of its leader belonged to the Native America of 2.0.

- Unique unit: **Mohawk Warrior** (replaces the swordsman; needs no iron, +33% strength in forests and jungles)
- Unique building: **Longhouse** (replaces the forge; only +10% production, but +1 production for each forest tile that the city works)

**Civilization trait: People of the Forest** (`TRAIT_FOREST_PEOPLE`)
- Effect: forests in your territory count as roads, and improvements keep the forest. Starts near forests.
- In short: living in the forest without cutting it. Move fast through a forest country without building roads.

**Hiawatha** (Protective, Agricultural): **Keeper of the Forest** (`TRAIT_FOREST_KEEPER`)
- Effect: forests spread more easily (+40%). Land non-combat units get Woodsman II.
- In short: a chief who grows the forest. New forests become production in the longhouses, and he spreads the land of his people himself.

## Brazil (new civilization)

A new civilization of v3. Its trait belonged to the Khmer in 2.0; the change from forest to jungle is an addition.

- Unique unit: **Fatherland Volunteer** (replaces the rifleman; +25% attack against enemies in forests and jungles)
- Unique building: **Botanical Garden** (replaces the observatory; only +20% research, but +1 commerce for each jungle tile that the city works)

**Civilization trait: People of the Jungle** (`TRAIT_JUNGLE_PEOPLE`)
- Effect: +2 food on jungle. Jungle is not unhealthy but gives +0.5 health. Jungle in your territory counts as a road, and improvements keep the jungle. Forests on grassland in your territory become jungle with a 1% chance each turn. Starts near jungle.
- In short: the jungle that others avoid becomes the best land. Jungle cities grow without clearing.

**Pedro II** (Industrious, Maritime): **Carnival** (`TRAIT_CARNIVAL`)
- Effect: a city of size 8 or more without angry citizens and without unhealthiness celebrates We Love the King Day every turn. Its maintenance is 0 during the celebration.
- In short: an emperor whose whole country celebrates. A big city that is happy and healthy costs nothing, so even distant cities are worth growing.

## Venice (new civilization)

A new civilization of v3.

- Unique unit: **Great Galley** (replaces the trireme; strength 3, carries 2 land units)
- Unique building: **Arsenale** (replaces the drydock; needs Compass instead of Steel)

**Civilization trait: Rialto** (`TRAIT_RIALTO`)
- Effect: you can export resources that you have imported. The AI offers up to twice as much gold in one deal. You can build the headquarters of a corporation without a great person, for 600 production (the technology and the resources are needed as before). In your cities, corporations that use the same resources do not compete: one city can have any number of them, headquarters too. You can trade gold without the technology.
- In short: a country that trades in resources and corporations. Buy resources cheap, sell them dear, and collect the headquarters without waiting for great people. One city can even hold every corporation.

**Enrico Dandolo** (Financial, Maritime): **Fourth Crusade** (`TRAIT_FOURTH_CRUSADE`)
- Effect: whatever its attitude, an AI declares war on another civilization if you pay enough in a deal. The first coastal city that the hired AI takes from the enemy in this war becomes yours, with 2 units as a garrison.
- In short: a doge who fights with the armies of others. Choose whom to hire and whom to attack, and a city on the coast comes to you.

## Austria (new civilization)

A new civilization of v3.

- Unique unit: **Hussar** (replaces the cavalry; 3 moves, 40% withdrawal chance)
- Unique building: **Coffee House** (replaces the grocer; +1 happiness, +25% great people)

**Civilization trait: Tu Felix Austria Nube** (`TRAIT_TU_FELIX_AUSTRIA`)
- Effect: a deal can include a Royal Marriage for 30 turns, once with each civilization. The AI agrees when its attitude is Pleased or better. Both sides like each other more during the marriage (+2). When the term is over and the other side has 3 cities or more, you inherit the one closest to your capital, but never its capital. If someone else conquers the capital of the AI during the marriage, you inherit all the cities it has left. War between the two ends the marriage and the claim. You can marry a civilization that has 3 cities or more, is not at war with you or in your team, and has never been married to you (never in a One-City Challenge). The AI refuses while it plans a war against you, or when you are its worst enemy. Other leaders like you more (+2).
- In short: more cities without war. Marry a country that is about to fall or a neighbor that flourishes, and you inherit different things.

**Maria Theresa** (Organized, Protective): **Mother of the Realm** (`TRAIT_MOTHER_OF_THE_REALM`)
- Effect: when the attitude of an AI reaches Friendly, you gain one of its basic traits that you do not have, once for each AI and for good.
- In short: an empress who turns friendship into strength. The more friends, the more traits, and the partner of a marriage can become a teacher as well.

## Minoans (new civilization)

A new civilization of v3.

- Unique unit: **Cretan Archer** (replaces the archer; 2 first strikes, +25% strength on its own land)
- Unique building: **Bull-Leaping Court** (replaces the colosseum; +2 happiness, +2 culture)

**Civilization trait: Stores of the Palace** (`TRAIT_PALACE_STORES`)
- Effect: each turn, 30% of the surplus food in a trade network goes to other cities: first to those that starve, and the rest to those that can grow, the smallest first. A city where another citizen would be angry sends all of its surplus. The food arrives as 1.5 times what was sent.
- In short: one granary for the whole country. A big city that has grown as far as it can becomes the farm that raises the small cities you have just founded and the production cities in the hills.

**Minos** (Protective, Maritime): **The Labyrinth and the Tribute** (`TRAIT_LABYRINTH_AND_TRIBUTE`)
- Effect: when someone declares war on you, your land becomes a labyrinth, and units at war with you can pass only where there is no wall. The walls fall when you are at peace with every civilization. If a war goes in your favor when you make peace, the enemy also pays a tribute: 3 times, every 9 turns (scaled by game speed), 1 population of its biggest city moves to your capital. A new war between the two ends it.
- In short: a king whose attackers regret coming. Wear their army down in the labyrinth, make peace while you are ahead, and the tribute still arrives after the war.

## Hittites (new civilization)

A new civilization of v3.

- Unique unit: **Three-Man Chariot** (replaces the chariot; strength 5, 1 first strike, cost 35)
- Unique building: **Lion Gate** (replaces walls; +2 culture, which stays after walls are obsolete)

**Civilization trait: Secret of Iron** (`TRAIT_SECRET_OF_IRON`)
- Effect: iron is visible from the start, and Iron Working can be researched without any prerequisite (and received by trade). Until the Hittites have Iron Working or are gone, it costs every other civilization twice as much to research (also those that have not met them).
- In short: the civilization that gets hold of iron first. Research it early and attack with swordsmen, or leave it alone and keep the others paying double. Axemen and spearmen can be built with iron without Iron Working.

**Hattusili III** (Spiritual, Equestrian): **Treaty of Kadesh** (`TRAIT_TREATY_OF_KADESH`)
- Effect: can sign defensive pacts without Military Tradition (the other side does not need it either). At the start of the game, turns on the game option Permanent Alliances for the whole game (a permanent alliance still needs its technology).
- In short: a king who protects himself with treaties. Cover your back with pacts from early on, and let those friendships grow into permanent alliances.

## Indonesia (new civilization)

A new civilization of v3.

- Unique unit: **Kris Swordsman** (replaces the swordsman; gets one random promotion after its first victory: Combat I, City Raider I, Medic I, Amphibious, March or Commando)
- Unique building: **Candi** (replaces the monument; +25% great people birth rate, and never becomes obsolete)

**Civilization trait: Nusantara** (`TRAIT_NUSANTARA`)
- Effect: each coastal city can move one unit a turn to another coastal city of yours up to 10 tiles away (it works like the airlift of an airport). It reaches islands across shallow water, and with Astronomy also lands beyond the ocean. Starts near the sea.
- In short: many islands, one country. Troops cross from one coastal city to another without a ship.

**Gajah Mada** (Imperialistic, Maritime): **Spice Islands** (`TRAIT_SPICE_ISLANDS`)
- Effect: Nutmeg, Cloves and Cinnamon, resources that only Indonesia can see (+1 happiness each), appear in the forests and jungles of the tropics. They need Calendar and a plantation. In addition, the first three cities founded on another landmass than the capital, or on the coast at least 10 tiles from the capital, produce 2 of these resources, one kind each.
- In short: a minister who gathers spices from island to island. What is left over is something the others can get only by trading with you.

## Assyria (new civilization)

A new civilization of v3.

- Unique unit: **Siege Tower** (replaces the catapult; breaks down 16% of the defense of a city each turn, where the catapult breaks down 8%, and walls and castles do not slow it down; it also receives defensive bonuses)
- Unique building: **Ekal Masharti** (replaces the barracks; the effects of the barracks, and each one shortens the revolt of every city that Assyria conquers by 10%. Those of all your cities add up: with ten there is no revolt)

**Civilization trait: Spoils of Clay** (`TRAIT_TABLET_SPOILS`)
- Effect: when you conquer a city, you take one technology of its civilization (you choose among those you could research now). Without such a technology you get research: 20 per population, 20% of the cost of the buildings and 10% of the culture (the parts for population and buildings scale with the game speed). Both only once per city. The cities of the barbarians give only research. You also get it when you destroy the city.
- In short: a civilization that does its research by war. The more advanced the enemy, the more it pays. Point at a city to see how many technologies there are to choose from.

**Tiglath-Pileser III** (Imperialistic, Equestrian): **Provinces of the Empire** (`TRAIT_IMPERIAL_PROVINCES`)
- Effect: at war, a land combat unit that ends the turn on enemy land occupies the tile (not cities), which becomes your territory. Occupied land goes back 10 turns after the peace, or when no combat unit of yours has stood on it for 5 turns.
- In short: a king who takes the land tile by tile. The farms and the resources of the enemy are yours before the city falls.

**Ashurbanipal** (Philosophical, Equestrian): **Siege of Babylon** (`TRAIT_SIEGE_OF_BABYLON`)
- Effect: you besiege an enemy city when your units and ships close the 8 tiles around it without 2 open tiles side by side (peaks and lakes count as closed). A besieged city works only its own tile and gets no food, and its units do not heal. When its food runs out, the garrison loses 10% of its HP each turn, and after 5 turns (scaled by the game speed) the city surrenders: the garrison is disbanded, and you get the city with the population and the buildings that are left.
- In short: a king who takes cities without storming them. The buildings survive, so there is also more research when there is no technology to take.

## Ryukyu (new civilization)

A new civilization of v3.

- Unique unit: **Tribute Ship** (replaces the caravel; can carry out a small trade mission in a foreign port, which uses up the ship and brings about 60 to 180 gold at normal speed)
- Unique building: **Gusuku** (replaces the castle; costs 80 instead of 100 and never becomes obsolete)

**Civilization trait: Bridge of Nations** (`TRAIT_BRIDGE_OF_NATIONS`)
- Effect: you can be the vassal of any number of civilizations at the same time, also as a human player. With Writing you can become a vassal without waiting for Feudalism. You stay out of wars between your masters and remain the vassal of both. Being a vassal causes no unhappiness, and each master gives +1 happiness and +1 health in every city. The capital gets 25% of the commerce that each master has from its foreign trade routes (the master loses nothing). AI masters demand a resource at most once every 20 turns, all of them together (scaled by the game speed).
- In short: the more masters you bow to, the more you gain. A master cannot declare war on you, and when someone attacks you, all of them join on your side. In return you are drawn into every other war they fight, and refusing a tribute means war with that master.

**Sho Shin** (Spiritual, Maritime): **The Aji of Shuri** (`TRAIT_AJI_OF_SHURI`)
- Effect: for each gusuku in your other cities, the capital gets 1 free specialist, +1 happiness and +1 health.
- In short: a king whose castles in the country make the capital grow. A gusuku never becomes obsolete, so every new city can make Shuri bigger.

## Florence

**Civilization trait: City of Flowers** (`TRAIT_CITY_OF_FLOWERS`, v4)
- Effect: a Cultural Victory needs only one city, with 100,000 culture (for others 3 cities with 50,000, at normal speed). There are two culture levels above Legendary: "Legendary Lv2" at 70,000 and "Legendary Lv3" at 85,000, and with each the borders of the city reach one tile further.
- In short: a civilization that stakes everything on one city. No other city has borders as wide, and the whole world knows where to strike.

**Cosimo de' Medici** (Expansive, Creative; v4): **Medici Bank** (`TRAIT_MEDICI_BANK`)
- Effect: 20% of the culture that the foreign cities on the trade routes of all your cities make each turn also goes to your capital. They lose nothing.
- In short: a banker who adorns his city with the art of others. Open borders with cultured nations, and trade routes that stay open, are the short way to victory.

The unique unit, the **Condottiere** (replaces the Knight), needs neither horses nor iron, gains gold equal to twice the strength of each unit it beats, and is upgraded for half the price. The unique building, the **Bottega** (replaces the Forge), has room for 2 artists and gives +2 culture for each world wonder in its city.

## Scythia

**Civilization trait: Blood Brothers** (`TRAIT_BLOOD_BROTHERS`, v4)
- Effect: when a city trains a mounted unit (from the chariot and the war elephant to the cavalry), a second unit of the same type comes with it at no cost. The second one gets 50% of the experience that the city gives. Hurried production brings two as well. There are more horses and plains near the start.
- In short: a civilization that wins by the number of its riders. They do cost upkeep for two, so keep an army like this fed with plunder, or build Kurgans for it. When the age of the horse is over, so is this advantage.

**Tomyris** (Creative, Equestrian; v4): **Skin of Blood** (`TRAIT_SKIN_OF_BLOOD`)
- Effect: each time one of your units wins a fight, it heals 30% of its full health (in attack and in defense, ships too).
- In short: a queen who does not stop as long as she wins. Let the first rider of a pair wear the enemy down and the second one finish him off: the second moves on almost unhurt.

The unique unit, the **Saka Horse Archer** (replaces the Horse Archer), needs no horses and has 2 first strikes, but a strength of 5 (Horse Archer: 6). The unique building, the **Kurgan** (replaces the Monument), lets you keep 2 more units without upkeep and never becomes obsolete.
