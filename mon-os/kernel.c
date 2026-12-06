void kernel_main(void) {
    // Adresse de la mémoire vidéo en mode texte VGA
    char *video_memory = (char *) 0xB8000;
    const char *message = "Bienvenue sur MonOS !";

    // Effacer l'écran (80 colonnes x 25 lignes)
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i+1] = 0x07; // Gris sur fond noir
    }

    // Afficher le message
    for (int i = 0; message[i] != '\0'; i++) {
        video_memory[i * 2] = message[i];
        video_memory[i * 2 + 1] = 0x0A; // Texte vert clair
    }

    // Boucle infinie pour ne pas quitter
    while(1) {}
}
