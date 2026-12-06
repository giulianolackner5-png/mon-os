// Définition des couleurs VGA (Fond | Texte)
#enum Color {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3,
    RED = 4, MAGENTA = 5, BROWN = 6, LIGHT_GREY = 7,
    DARK_GREY = 8, LIGHT_BLUE = 9, LIGHT_GREEN = 10,
    WHITE = 15
};

unsigned short make_vga_entry(char c, unsigned char color) {
    return (unsigned short) c | (unsigned short) color << 8;
}

void kernel_main(void) {
    unsigned short *video_memory = (unsigned short *) 0xB8000;
    int width = 80;
    int height = 25;

    // 1. Remplir l'écran avec un fond gris foncé / bleu nuit
    unsigned char bg_color = (BLUE << 4) | LIGHT_GREY;
    for (int i = 0; i < width * height; i++) {
        video_memory[i] = make_vga_entry(' ', bg_color);
    }

    // 2. Dessiner la barre de titre en haut (fond bleu clair, texte blanc)
    unsigned char title_color = (LIGHT_BLUE << 4) | WHITE;
    char *title = "  MonOS v0.1 - Bureau Virtuel WebOS                        [Mode Test] ";
    for (int i = 0; title[i] != '\0' && i < width; i++) {
        video_memory[i] = make_vga_entry(title[i], title_color);
    }

    // 3. Dessiner la barre de statut en bas
    unsigned char status_color = (DARK_GREY << 4) | WHITE;
    char *status = " F1: Aide | F2: Terminal | F3: A propos                     Statut: OK ";
    int start_status = (height - 1) * width;
    for (int i = 0; status[i] != '\0' && i < width; i++) {
        video_memory[start_status + i] = make_vga_entry(status[i], status_color);
    }

    // 4. Afficher un message de bienvenue au centre
    char *msg = "Bienvenue dans ton environnement MonOS !";
    int msg_x = (width - 40) / 2;
    int msg_y = 12;
    unsigned char box_color = (BLUE << 4) | LIGHT_GREEN;
    for (int i = 0; msg[i] != '\0'; i++) {
        video_memory[msg_y * width + msg_x + i] = make_vga_entry(msg[i], box_color);
    }

    // Boucle infinie
    while(1) {}
}