#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../../settings/settings.h"
#include <stdio.h>
#include "../components/map.h"
#include "../tools/hitboxManager.h"
#include "../sdl/texture_defs.h"
#include "../sdl/renderTextures.h"
#include <unistd.h>

// Windows dimension constants
// gcc afficher.c -o main $(pkg-config --cflags --libs sdl2 SDL2_image) exec sous wsl

//-----------------------------------------------------------------------------------
// windowHeight et windowWidth sont définies dans settings.h donc ne pas REDECLARER ICI
//-------------------------------------------------------------------------------------

int main(void)
{

    if (SDL_Init(SDL_INIT_EVERYTHING))
    { // initialise tout
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s", SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    { // initialise les images
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s", IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    Map *gameMap = generateMap(NULL, 20);

    if (gameMap == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in generating map");
        exit(-1);
    }

    SDL_Window *window;
    window = SDL_CreateWindow("crossy window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              windowWidth, windowHeight, SDL_WINDOW_SHOWN); // crée la window et la fait apparaitre
    if (!window)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Renderer *renderer;
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED); //-1 initialise renderer = état du tracé
    if (!renderer)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Surface *background_surface = IMG_Load("./images/crossy_roads.png"); // charge l'image des routes
    if (!background_surface)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite surface init: %s", IMG_GetError());
        exit(-1);
    }

    SDL_Texture *road_Texture = SDL_CreateTextureFromSurface(renderer, background_surface); // récupère l'image d'avant et le render pr dessiner
    if (!road_Texture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite texture init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Surface *spriteSurface = IMG_Load("./images/crossy_chicken_hitbox.png");
    if (!spriteSurface)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite surface init: %s", IMG_GetError());
        exit(-1);
    }

    SDL_Texture *spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    if (!spriteTexture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite texture init: %s", SDL_GetError());
        exit(-1);
    }
    SDL_Surface *objectSurface = IMG_Load("./images/crossy_objects_hitbox.png");
    if (!spriteSurface)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object surface init: %s", IMG_GetError());
        exit(-1);
    }

    SDL_Texture *objectTexture = SDL_CreateTextureFromSurface(renderer, objectSurface);
    if (!spriteTexture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object texture init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Surface *deathSurface = IMG_Load("./images/death screen.png");
    if (!deathSurface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object surface init: %s", IMG_GetError());
        exit(-1);
    }
    SDL_Texture *deathTexture = SDL_CreateTextureFromSurface(renderer, deathSurface);
    if (!deathTexture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object texture init: %s", SDL_GetError());
        exit(-1);
    }


    // Initialisation des textures (découpages pour routes et objets, voir sdl/texture_defs.c)
    initTextureDefinitions();

    //------------------------------------------------------------------------------------------
    // la texture de poulet se découpe au seins de la fonction pour tracer la window

    //---------------------------Exemples------------------------------------------------------------//
    SDL_Rect object2;
    object2.x = 0;
    object2.y = 66 * 6;
    object2.h = 65;
    object2.w = 75;
    SDL_Rect object3;
    object3.x = 75;
    object3.y = 66 * 6;
    object3.h = 65;
    object3.w = 75;
    // 2 voiture collé ensemble dos a dos
    //-------------------------------------------------------------------------------------------

    SDL_FreeSurface(background_surface);
    SDL_Event event;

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

    //------------
    Coordonnees *init_coord = createCoordonnees(320, 600); // coordonnées de base du poulet (coin en haut a gauche de son rect)
    Joueur *chicken = createJoueur(init_coord);            // on initialise le joueur
    // Démarage de la boucle du jeu
    while (running)
    {
        spawnVehicule(gameMap);
        updatePosition(gameMap);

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
                        gameMap=generateMap(gameMap, 20);
                        spawnVehicule(gameMap);
                        distance+=1;
                    }
                    if (distance >-2) 
                    //boucle de gestion des déplacement et uniquement du déplacement
                    {
                    chicken->coos->y -= 66;
                    tile_ckicken+=1;
                    distance -= 1;
                    direction = 1;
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
        //-------------------------------------Algorithme du peintre-------------------------------------------
        if (SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE)) // désine sur fond blanc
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

        MapParent *currentRoute = gameMap->firstRoute;
        int tileIndex = 0;

        while (currentRoute != NULL && tileIndex < 10)
        {

            // Affichage de la route
            renderRoad(renderer, road_Texture, currentRoute, &tiles[tileIndex]);

            //Affichage des objets de la route
            MapChild *currentobject = currentRoute->firstChild;
            while (currentobject != NULL)
            {

               renderObject(renderer, objectTexture, currentobject);

                // On va tester les collisions objets poulet pr tt la tile ou est le poulet-------------------------------
                if (tile_ckicken == tileIndex)
                {
                    printf("chicken : %d", chicken->coos->y);
                    printf("obj: %d", currentobject->element->coos->y);
                    COLLISION_TYPE collision = checkHitbox(chicken, currentobject->element, currentRoute->element);
                    switch (collision)
                    {
                    case COLLISION_FATAL:
                        printf("COllision fatal\n");
                        //running = 0; // si collision fatale on ferme la window
                        break;
                    case COLLISION_BLOCKING: // va inverser le dépalcement chicken suivant sa direction et rien faie si ya pas eu de déplacement
                    printf("collision blocking\n");
                        if (direction == 1)
                        { // reset le dépalcement vers le haut
                            chicken->coos->y += 66;
                            tile_ckicken -= 1;
                            distance += 1;
                        }
                        if (direction == -1)
                        { // bas
                            chicken->coos->y -= 66;
                            tile_ckicken += 1;
                            distance -= 1;
                        }
                        if (direction == 2)
                        { // droite
                            chicken->coos->x -= 66;
                            side_dist -= 66;
                        }
                        if (direction == -2)
                        { // gauche
                            chicken->coos->x += 66;
                            side_dist += 66;
                        }
                        break;
                    case COLLISION_LOG:
                    printf("collision log\n");
                        break;
                    case COLLISION_NONE:
                    printf("no collision\n");
                        break;
                    }
                }

                currentobject = currentobject->next;
            }

            SDL_RenderCopy(renderer, objectTexture, &left_red_car, &object2);
            SDL_RenderCopy(renderer, objectTexture, &right_red_car, &object3);
            //--------------
            // Affichage du poulet
            SDL_Rect spriteRect = {.x = offset * spritedist, .y = 80 + sprite_row, .w = spriteWidth, .h = spriteHeight};
            SDL_Rect destRect = {.x = 320 + side_dist, .y = 600 + 66 * distance, .w = 50, .h = spriteHeight - 80};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &destRect);

            currentRoute = currentRoute->next;
            tileIndex++;
        }
        //affiche le death screen
        if(running==0){SDL_RenderCopy(renderer, deathTexture, &death, &endscreen);}

        SDL_RenderPresent(renderer); // dessine les données du renderer

        //fermeture fenetre
        if(running==0){
            sleep(3);
        }

        usleep(30000);
    }
    //------------------------------------------------------------------------------------------------
    SDL_DestroyTexture(road_Texture);
    SDL_DestroyTexture(spriteTexture);
    SDL_DestroyTexture(objectTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    return 0;
}
