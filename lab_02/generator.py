from random import choice, randint

file_name = input("Введите название файла: ")
records_cnt = int(input("Введите количество записей: "))

authors_list = [
    "Ivanov", "Smirnov", "Kuznecov", "Popov", "Vasilev", "Petrov", 
    "Sokolov", "Mihajlov", "Novikov", "Fedorov", "Morozov", "Volkov", "Alekseev", "Lebedev", 
    "Semenov", "Egorov", "Pavlov", "Kozlov", "Stepanov", "Nikolaev", "Orlov", "Andreev", "Makarov", 
    "Nikitin", "Zaharov", "Zajcev", "Solovev", "Borisov", "Yakovlev", "Grigorev", "Romanov", 
    "Vorobev", "Sergeev", "Kuzmin", "Frolov", "Aleksandrov", "Dmitriev", "Korolev", "Gusev", "Kiselev",
    "Tihonov", "Filippov", "Chernov", "Bykov", "Moskov", "Sidorov", "Belov", "Komarov", "Lapin", "Baranov",
    "Medvedev", "Ershov", "Nazarov", "Potapov", "Zhukov", "Vinogradov", "Davydov", "Golubev", "Krylov", "Nikiforov",
    "Savin", "Gorbunov", "Karpov", "Afanasev", "Vlasov", "Maksimov", "Kalashnikov", "Fomin", "Naumov", "Gavrilov",
    "Rodionov", "Markov", "Polyakov", "Timofeev", "Chernykh", "Karpov", "Artemev", "Efremov", "Isaev", "Trofimov",
    "Mironov", "Loginov", "Sorokin", "Konovalov", "Parshin", "Zuev", "Kovalev", "Voronin", "Kulikov", "Kuznetsov",
    "Bogdanov", "Lobanov", "Ryabov", "Sobolev", "Zhuravlev", "Gromov", "Fetisov", "Panov", "Kostin", "Samsonov"
]

book_names_list = [
    "Echo", "Nexus", "Vortex", "Quantum", "Oracle", "Legacy", "Genesis", "Horizon", "Infinity", "Dynamo",
    "Catalyst", "Phoenix", "Odyssey", "Apex", "Zenith", "Pinnacle", "Summit", "Crest", "Peak", "Vertex",
    "Fusion", "Synergy", "Momentum", "Velocity", "Accord", "Harmony", "Serenity", "Tranquil", "Ethereal", "Luminous",
    "Radiance", "Brilliance", "Splendor", "Majesty", "Grandeur", "Magnum", "Titan", "Colossus", "Behemoth", "Leviathan",
    "Phoenix", "Griffin", "Dragon", "Wyvern", "Basilisk", "Chimera", "Kraken", "Hydra", "Cerberus", "Sphinx",
    "Avalon", "Olympus", "Elysium", "Utopia", "Arcady", "Eden", "Paragon", "Epitome", "Quintessence", "Acme",
    "Cipher", "Enigma", "Puzzle", "Riddle", "Conundrum", "Mystery", "Phenomenon", "Miracle", "Wonder", "Marvel",
    "Nebula", "Galaxy", "Cosmos", "Universe", "Nova", "Supernova", "Pulsar", "Quasar", "Comet", "Asteroid",
    "Eclipse", "Twilight", "Dawn", "Dusk", "Sunrise", "Sunset", "Moonlight", "Starlight", "Daybreak", "Nightfall",
    "Whisper", "Silence", "Echo", "Murmur", "Shadow", "Phantom", "Specter", "Wraith", "Ghost", "Spirit",
    "Torch", "Blaze", "Inferno", "Flame", "Spark", "Ember", "Glow", "Shimmer", "Glimmer", "Flicker"
]

publishers_list = [
    "Progress", "Science", "Knowledge", "Horizon", "Vector", "Aspect", "Formula", "Concept", "Paradigm", "Doctrine",
    "Academy", "University", "Institute", "College", "School", "Studio", "Gallery", "Theatre", "Museum", "Library",
    "Archive", "Fund", "Union", "Alliance", "League", "Society", "Club", "Center", "Base", "Foundation",
    "Source", "Spring", "Well", "Fountain", "Stream", "River", "Ocean", "Sea", "Lake", "Bay",
    "Peak", "Summit", "Vertex", "Pinnacle", "Zenith", "Apex", "Crest", "Crown", "Top", "Height",
    "Star", "Sun", "Moon", "Planet", "Comet", "Galaxy", "Nebula", "Orbit", "Satellite", "Rocket",
    "Forest", "Garden", "Park", "Grove", "Meadow", "Field", "Valley", "Mountain", "Cave", "Cliff",
    "Crystal", "Diamond", "Ruby", "Emerald", "Sapphire", "Amber", "Jade", "Pearl", "Opal", "Quartz",
    "Phoenix", "Dragon", "Griffin", "Unicorn", "Pegasus", "Kraken", "Sphinx", "Basilisk", "Chimera", "Hydra",
    "Torch", "Lantern", "Beacon", "Lighthouse", "Lamp", "Candle", "Flame", "Spark", "Glow", "Radiance"
]

pages_list = list(range(60, 900, 1))

industries_list = [
    "Programming", "Mathematics", "Physics", "Chemistry", "Biology",
    "Engineering", "Robotics", "Electronics", "Telecommunications", "Aerospace",
    "Automotive", "Construction", "Energy", "Medicine", "Biotechnology",
    "Nanotechnology", "Geology", "Meteorology", "Oceanography", "Agriculture"
]

years_list = list(range(1500, 2026, 1))

ages_list = [0, 6, 12, 16]

with open(file_name, "wt") as file:
    for i in range(records_cnt):
        line = ""
        author = choice(authors_list)
        name = choice(book_names_list)
        publisher = choice(publishers_list)
        page = choice(pages_list)
        type = randint(0, 2)
        industry = choice(industries_list)
        origin = randint(0, 1)
        year = choice(years_list)
        art_type = randint(0, 2)
        age = choice(ages_list)
        child_books_type = randint(0, 1)
        line += (author + " " + name + " " + publisher + " " + str(page) + " " + str(type) + " ")
        if type == 0:
            line += (industry + " " + str(origin) + " " + str(year))
        elif type == 1:
            line += (str(art_type))
        elif type == 2:
            line += (str(age) + " " + str(child_books_type))
        file.write(line + "\n")
        
        