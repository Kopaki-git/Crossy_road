#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../../settings/settings.h"
#include <stdio.h>
#include "../components/map.h"
#include "../tools/hitboxManager.h"
#include "../sdl/texture_defs.h"
#include "../sdl/renderTextures.h"
#include "../sdl/sdl_ressources.h"
#include <unistd.h>
#include "../ai/ai.h"
#include <time.h>


void simulation(int* scoreE)
{
    srand(time(NULL));
    initSDL();

    Map *gameMap = generateMap(NULL,20);

    if (gameMap == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in generating map");
        exit(-1);
    }

    // Initialisation des textures (découpages pour routes et objets, voir sdl/texture_defs.c)
    initTextureDefinitions();


    SDL_FreeSurface(background_surface);
    
    
    bool ia = true;

    int frameCount = 0;
    int running = 1;
    int offset = 0;
    int distance = 0;
    int sprite_row = 0; // row d'affichage pour les bonnes frames de poulet
    int side_dist = 0;  // distance latérale
    int spriteWidth = 100;
    int spritedist=130;
    int spriteHeight = 130;
    int tile_ckicken = 0; // garde en mémoire le numéro de la tile ou est le poulet pr tester partiellement les collision objets
    int direction = 0;    // sauvegarde dans quelle direction va le poulet pr les collisions 1->vers le haut -1-> vers le bas 2->vers la droite -2->vers la gauche
    int score = 0;
    int lastScore = 0;
    int framesSinceLastScoreIncrease = 0;
    const int MAX_FRAMES_WITHOUT_PROGRESS = 100; // Ajustez cette valeur selon vos besoins
    bool onLog = false; // pour savoir si le poulet est sur un rondin
    //------------

    Coordonnees *init_coord = createCoordonnees(320, 600); // coordonnées de base du poulet (coin en haut a gauche de son rect)
    Joueur *chicken = createJoueur(init_coord);            // on initialise le joueur
    // Démarage de la boucle du jeu
    
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    for (int i = 0; i<1000;i++){
        spawnVehicule(gameMap);
        updatePosition(gameMap);
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;


    while (running) {
        frameCount++;
    
        // Vérification de la stagnation du score
        if (score == lastScore) {
            framesSinceLastScoreIncrease++;
            if (framesSinceLastScoreIncrease >= MAX_FRAMES_WITHOUT_PROGRESS) {
                running = 0;
                break;
            }
        } else if (score > lastScore + 1) { // Le score a augmenté d'au moins 2
            lastScore = score;
            framesSinceLastScoreIncrease = 0;
        }
    
        // int directions[5] = {1,-1,2,-2,3};
        // possibleMoves(chicken,gameMap,directions);
        //printf("(%d, %d) | \n", chicken->coos->x, chicken->coos->y);
        // for (int i = 0; i < 5; i++){
        //     printf("%d ", directions[i]);
        // }
        // printf(" %d", choix1(chicken,gameMap,directions));
        // printf("\n");
        
        
        spawnVehicule(gameMap);
        updatePosition(gameMap);
        
        // Réinitialise les flags de collision pour cette frame
        bool foundCollision = false;
        bool waterCollision = false;
        bool logCollision = false;

        // Pour chaque route
        MapParent *currentRoute = gameMap->firstRoute;
        int tileIndex = 0;

        // Premier passage : gestion des collisions
        while (currentRoute != NULL && tileIndex < 10) {
            // Si on est sur la tile du poulet
            if (tile_ckicken == tileIndex) {
                chicken->coos->y = currentRoute->element->ligne;

                // Vérifie le type de route
                if (currentRoute->element->type == WATER) {
                    waterCollision = true;
                } else {
                    // Quand le poulet quitte l'eau, on arrondit sa position x
                    if (onLog) {
                        int n = (int)((chicken->coos->x + 33) / 66); // +33 pour arrondir au plus proche
                        chicken->coos->x = -10 + 66 * n;
                        side_dist = chicken->coos->x - 320;
                    }
                    onLog = false;
                }

                // Vérifie les collisions avec tous les objets de la route
                MapChild *currentObject = currentRoute->firstChild;
                while (currentObject != NULL) {
                    COLLISION_TYPE collision = checkHitbox(chicken, currentObject->element, currentRoute->element);
                    
                    switch (collision) {
                        case COLLISION_LOG:
                            logCollision = true;
                            onLog = true;
                            foundCollision = true;
                            break;
                            
                        case COLLISION_FATAL:
                            running = 0;
                            foundCollision = true;
                            break;
                            
                        case COLLISION_BLOCKING:
                            // Annule le dernier déplacement en fonction de la direction
                            if (direction == 1) { // vers le haut
                                chicken->coos->y += 66;
                                tile_ckicken -= 1;
                                distance += 1;
                            } else if (direction == -1) { // vers le bas
                                chicken->coos->y -= 66;
                                tile_ckicken += 1;
                                distance -= 1;
                            } else if (direction == 2) { // vers la droite
                                chicken->coos->x -= 66;
                                side_dist -= 66;
                            } else if (direction == -2) { // vers la gauche
                                chicken->coos->x += 66;
                                side_dist += 66;
                            }
                            foundCollision = true;
                            break;
                            
                        default:
                            // Ne réinitialise pas onLog ici, seulement si on n'est pas sur l'eau
                            break;
                    }
                    currentObject = currentObject->next;
                }

                // Vérifie l'état final après avoir testé toutes les collisions
                if (waterCollision && !logCollision) {
                    running = 0; // Le joueur est dans l'eau sans être sur un rondin
                }
            }
            
            // Update la position du poulet si sur un rondin
            if (onLog && tile_ckicken == tileIndex) {
                chicken->coos->x += currentRoute->element->vitesse;
                side_dist = chicken->coos->x - 320;
            }

            currentRoute = currentRoute->next;
            tileIndex++;
        }

        // Réinitialisation pour le rendu
        currentRoute = gameMap->firstRoute;
        tileIndex = 0;

        //-------------------------------------Algorithme du peintre-------------------------------------------
        if (SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE))
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in set render draw color: %s", SDL_GetError());
        SDL_RenderClear(renderer);

        // découpe des rectangle au seins de la fenetre de jeu (1 rectangle = 1 route)
        SDL_Rect tiles[10];
        for (int i = 0; i < 10; i++)
        {
            tiles[i].x = 0;
            tiles[i].y = 66 * (9-i);
            tiles[i].h = 75;
            tiles[i].w = windowWidth;
        }

        // Deuxième passage : rendu
        while (currentRoute != NULL && tileIndex < 10)
        {

            // Affichage de la route
            renderRoad(renderer, road_Texture, currentRoute, &tiles[tileIndex]);

            //Affichage des objets de la route
            MapChild *currentobject = currentRoute->firstChild;
            while (currentobject != NULL)
            {

               renderObject(renderer, objectTexture, currentobject);

                currentobject = currentobject->next;
            }

        
            //--------------
            // Affichage du poulet
            SDL_Rect spriteRect = {.x = offset * spritedist, .y = 80 + sprite_row, .w = spriteWidth, .h = spriteHeight};
            SDL_Rect destRect = {.x = 320 + side_dist, .y = 600 + 66 * distance, .w = 50, .h = spriteHeight - 80};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &destRect);

            currentRoute = currentRoute->next;
            tileIndex++;
        }
        SDL_Event event;
        if (ia && frameCount%5==0){

            int directions[5] = {1,-1,2,-2,3};
            possibleMoves(chicken,gameMap,directions);
            //printf("%d : ", frameCount);
            int mv = choix2(chicken,gameMap,directions);
            
            //printf("%d\n",mv);

            SDL_Keycode touche;
            switch(mv)
            {
            case 1: 
                touche = SDLK_UP;
                break;
            case -1:
                touche = SDLK_DOWN;
                break;
            case 2:
                touche = SDLK_RIGHT;
                break;
            case -2:
                touche = SDLK_LEFT;
                break;
            case 3:
                touche = SDLK_0;
                break;
            }
        event.type = SDL_KEYDOWN;
        event.key.keysym.sym = touche;
        event.key.keysym.scancode = SDL_GetScancodeFromKey(touche);
        event.key.state = SDL_PRESSED;
        SDL_PushEvent(&event);
        }
        

        if (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                running = 0;
                break;
            case SDL_KEYDOWN: // bouton appuyer
                switch (event.key.keysym.sym)
                {
                case SDLK_DOWN:
                    direction = 0; // reset a chaque boucle évite pb du poulet qui monte puis ne peut plus monter mais direction reste 1
                    if (distance < 0)
                    {                           // Si le poulet peut encore se déplacer
                        chicken->coos->y += 66; // actulalisation position poulet
                        tile_ckicken -= 1;
                        distance += 1;
                        direction = -1;
                    }
                    offset += 1;
                    offset %= 4;
                    sprite_row = 0;
                    break;
                case SDLK_UP:
                    //condition de regénération de map en amont du déplacement
                    if(tile_ckicken==2){
                        tile_ckicken-=1;
                        gameMap=generateMap(gameMap,20);
                        distance+=1;
                        score+=1;
                    }
                    if (distance >-2) 
                    //boucle de gestion des déplacement et uniquement du déplacement
                    {
                    tile_ckicken+=1;
                    if(tile_ckicken!=2){chicken->coos->y -= 66;}
                    distance -= 1;
                    direction = 1;
                    if (score == tile_ckicken - 1) score += 1;
                    }
                    //gestion affichage du poulet sur la window
                    offset += 1;
                    offset %= 4;
                    sprite_row = 155 * 3;
                    break;
                case SDLK_LEFT:
                    if (side_dist >= -66 * 4)
                    {
                        chicken->coos->x -= 66;
                        side_dist -= 66;
                        direction = -2;
                    }
                    offset += 1;
                    offset %= 4;
                    sprite_row = 150 * 2;
                    break;
                case SDLK_RIGHT:
                    if (side_dist <= 66 * 4)
                    {
                        chicken->coos->x += 66;
                        side_dist += 66;
                        direction = 2;
                    }
                    offset += 1;
                    offset %= 4;
                    sprite_row = 145 * 1;
                    break;
                }
            }
        }

        SDL_Color White = {255,255,255};  // example score
        char scoreText1[50];
        char scoreText[50];
        snprintf(scoreText, sizeof(scoreText), "Score : %d", score);
        snprintf(scoreText1, sizeof(scoreText), " %d", score);

        //affiche le death screen + score -----------------------------------------
        if(running==0){
            SDL_RenderCopy(renderer, deathTexture, &death, &endscreen);
            SDL_Surface* surfaceEndScore = TTF_RenderText_Solid(Sans, scoreText1, White);
            SDL_Texture* endScore = SDL_CreateTextureFromSurface(renderer, surfaceEndScore);
            SDL_Rect Message_rect;
            Message_rect.x = 200;
            Message_rect.y = 125;
            Message_rect.w = surfaceEndScore->w*4;
            Message_rect.h = surfaceEndScore->h*4;
            SDL_RenderCopy(renderer, endScore, NULL, &Message_rect);
            SDL_FreeSurface(surfaceEndScore);
            SDL_DestroyTexture(endScore);
        }
        //--------------------------------------------------------

        //affichage de score dynamique--------------------------------------------
        if(running ==1){
        SDL_Surface* surfaceScore = TTF_RenderText_Solid(Sans,scoreText, White);
        SDL_Texture* Score = SDL_CreateTextureFromSurface(renderer, surfaceScore);
        SDL_Rect Score_rect;
        Score_rect.x = 0;
        Score_rect.y = 0;
        Score_rect.w = surfaceScore->w*2;
        Score_rect.h = surfaceScore->h*2;
        SDL_RenderCopy(renderer, Score, NULL, &Score_rect);
        SDL_FreeSurface(surfaceScore);
        SDL_DestroyTexture(Score);
        }
        //------------------------------------------------------------------------

        SDL_RenderPresent(renderer); // dessine les données du renderer


        usleep(30000);
    }
    //------------------------------------------------------------------------------------------------
    *scoreE = score;
    SDL_DestroyTexture(road_Texture);
    SDL_DestroyTexture(spriteTexture);
    SDL_DestroyTexture(objectTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}

int main(void){
    int min = -2;
    int max = 4;
    int N = 5;
    for (int av = max; av>=min;av--){
        for (int re = min; re<=max;re++){
            for (int la = min; la<=max;la++){
                for (int at = min; at<=max;at++){
                    
                    double totalScore = 0.0;  // Changé en double
                    avancerBonus = av;
                    reculerBonus = re;
                    lateralBonus = la;
                    attendreBonus = at;
                    for (int i = 0; i < N;i++){
                        int score = 0;
                        simulation(&score);
                        totalScore += (double)score;  // Cast en double
                    }
                    double moyenne = totalScore / (double)N;  // Division avec des doubles
                    printf("%d | %d | %d | %d || %.2f \n", av, re, la, at, moyenne);  // %.2f au lieu de %lf
                }
            }
        }
    }
    return 0;
}