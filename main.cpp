///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Programmer: Amit Boodhoo
// Date: 10/30/2024
// Name: hw7
// Description: This is an asteroid game where a player who is a spaceship can use move around with either W,A,D or up,left, or right keys to then destroy asteroids and ships.
// They can destory them by clicking spacebar to shoot a bullet or run into the UFO or asteroid.
// The user has 5 lives once lives run out, they get a game over scree where they can click R to restart the game and get a higher score then they previously did starting off with 15 new asteroids
// Input: This program takes in user input through the user clicking W or up arrow to move up, A or left to move left, or D or right to move their spaceship right. Take is input if the user clicks spacebar which will send a bullet. Take in mouse input if they clicked X to close game. It takes input if the user clicks R to reset their lives and score
// Output: The output shows spaceship moving, bullets being shot where the user is aiming, and will reset the score and lives if R is clicked as well as close the game if X is clicked
// Other outputs are the images of the UFO,Heart,score text, lives text, gameover text, backgorund image, and sound when the UFO comes on screen.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// This includes the SFML graphics library for it to get rendered
#include <SFML/Graphics.hpp>
// This is here to include the time library for convenience
#include <time.h>
// Used to compute indexes for a key
#include <list>
// Used to perform mathematical operations
#include <cmath>
// This is here to allow sounds to be played
#include <SFML/Audio.hpp>
// This is to help include randomness for UFO
#include <cstdlib>

// Personal additions: Added other ways to move using W,A,D as up, left, and right. Added a font for the score that I am keeping track of. Adds three points if UFO is destroyed and 1 if the the asteroid is destroyed
// More personal additions: Added proper indentations to if and for loops.
// More personal additions: Added lives to game with an image of a heart to indicate their lives
// More personal additions: Added a gameover text with new font that allows them to click R to reset score, asteroids to 15, and lives to get a higerscore then last time after lives run out.
// More personal additions: When the the game is over player can not move and nothing moves until they hit R to restart the game.
// More personal additions: Added sound for when a bullet or play hits an asteroid
// More personal additions: Added sound for when the user shoots a bullet

// This is here to simplify access to SFML classes and functions
using namespace sf;
// This is the screen width
const int W = 1200;
// This is the screen height
const int H = 800;
// This is float for degrees to radians
float DEGTORAD = 0.017453f;
// The Animation class
class Animation {
public:
    // This is to initialize floats of the frame index and animation speed
    float Frame, speed;
    // This is the sprite object render
    Sprite sprite;
    // This is frame rectangles for animation
    std::vector<IntRect> frames;
    // This is the default constructor
    Animation() {}

    // This is another constructor for animation
    Animation(Texture &t, int x, int y, int w, int h, int count, float Speed) {
        // Initializes frams and speed
        Frame = 0;
        speed = Speed;
        // This for loop adds all the frames
        for (int i = 0; i < count; i++) {
            frames.push_back(IntRect(x + i * w, y, w, h));
        }
        // This sets the texture
        sprite.setTexture(t);
        // This set sprite origin to the center
        sprite.setOrigin(w / 2, h / 2);
        // This set initial texture rectangle
        sprite.setTextureRect(frames[0]);
    }

    ///////////////////////////////////////////
    //
    // Description: This function will update the animation frame
    // Inputs: It takes in the fram size and checks if ti is greater then 0
    // Outputs: If the value of n is greater than 0 it will set the correct frame
    //
    ///////////////////////////////////////////

    void update() {
        Frame += speed;
        int n = frames.size();
        if (Frame >= n) {
            // Have the loop go back to the start
            Frame -= n;
        }
        if (n > 0) {
            sprite.setTextureRect(frames[int(Frame)]);
        }
    }
    // This checks if the animation has reached the end
    bool isEnd() {
        return Frame + speed >= frames.size();
    }
};

// This is the entity class
class Entity {
public:
    // Initialize floats of position, velocity, radius, and angle
    float x, y, dx, dy, R, angle;
    // Bool statement to check whether the entity is alive
    bool life;
    // Entity name
    std::string name;
    // This is the Animation for the entity
    Animation anim;
    // Default values to alive
    Entity() {
        life = 1;
    }
    ///////////////////////////////////////////
    //
    // Description: This fucntion sets the initial values for an entity
    // Inputs: Takes in animation, x position, y position, angle, and radius values
    // Outputs: It does not output any values, rather it hold the values of animation, x position, y position, angle, and radius
    //
    ///////////////////////////////////////////
    void settings(Animation &a, int X, int Y, float Angle = 0, int radius = 1) {
        anim = a;
        x = X;
        y = Y;
        angle = Angle;
        R = radius;
    }
    ///////////////////////////////////////////
    //
    // Description: This holds the default update function to be overridden
    // Inputs: Holds the default update function to be overridden
    // Outputs: It does not output any values, rather it holds the default update function to be overridden
    //
    ///////////////////////////////////////////
    virtual void update() {};

    ///////////////////////////////////////////
    //
    // Description: This will allow the images and app to be drawn
    // Inputs: Takes in the input of where the position of each part of the app will be shown. Take input of asteroid position and hitbox
    // Outputs: It does not output any values, rather it holds the positions and other information for the app to be able to draw later on.
    //
    ///////////////////////////////////////////

    void draw(RenderWindow &app) {
        anim.sprite.setPosition(x, y);
        anim.sprite.setRotation(angle + 90);
        app.draw(anim.sprite);
        // This is for the hitboxes of the astroids
        CircleShape circle(R);
        circle.setFillColor(Color(255, 0, 0, 170));
        circle.setPosition(x, y);
        circle.setOrigin(R, R);
        //app.draw(circle);
    }

    // This is the destructor for Entity
    virtual ~Entity() {};
};

// This is the astroid class
class asteroid : public Entity {
public:
    asteroid() {
        // This will increment count when created
        count ++;
        dx = rand() % 8 - 4;
        dy = rand() % 8 - 4;
        name = "asteroid";
    }
    // This is a destructor for the astorids
    ~asteroid() {
        // This will decrease count when destroyed
        count --;
    }
    // These are the getters used to acces the private member values of the asteroid count
    static int getCount() {
        return count;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will update the asteroids position, speed, and make sure it is on screen after destroyed
    // Inputs: It takes in the asteroids position, speed, and make sure it is on screen after destroyed
    // Outputs: Does not output anything, rather it takes in the asteroids position, speed, and make sure it is on screen after destroyed
    //
    ///////////////////////////////////////////

    void update() {
        x += dx;
        y += dy;
        if (x > W){
            x = 0;
        }
        if (x < 0) {
            x = W;
        }
        if (y > H) {
            y = 0;
        }
        if (y < 0) {
            y = H;
        }
    }
private:
    // This will count the active asteroids
    static int count;
};
// Initialize it to zero for the asteroid class
int asteroid::count = 0;

// This is a class for the bullet coming out of the ship
class bullet : public Entity {
public:
    bullet() {
        name = "bullet";
    }

    ///////////////////////////////////////////
    //
    // Description: This function will update the bullets position, speed, and make sure if bullet is off the screen then the bullet will not show up anymore
    // Inputs: It takes in the bullets position, speed, and make sure if bullet is off the screen then the bullet will not show up anymore from takeing in the position of the bullet on screen
    // Outputs: Does not output anything, rather it takes in the bullets position, speed, checks if the bullet is on screen or not
    //
    ///////////////////////////////////////////

    void update() {
        dx = cos(angle * DEGTORAD) * 6;
        dy = sin(angle * DEGTORAD) * 6;
        // angle+=rand()%6-3;
        x += dx;
        y += dy;

        if (x > W || x < 0 || y > H || y < 0) {
            life = 0;
        }
    }
};


class player : public Entity {
public:
    bool thrust;

    player() {
        name = "player";
    }

    ///////////////////////////////////////////
    //
    // Description: This function will update the players position, speed, and make sure the player shows up on screen. If player leaves screen, then it enters on the other side.
    // Inputs: It takes in the players position, speed, and make sure the player shows up on screen. If player leaves screen, then it enters on the other side.
    // Outputs: Does not output anything, rather it takes in the players position, speed, and make sure the player shows up on screen. If player leaves screen, then it enters on the other side.
    //
    ///////////////////////////////////////////

    void update() {
        if (thrust){
        // This is for magnitude multiplied by radians how fast you accelerate is the 0.2
            dx += cos(angle * DEGTORAD) * 0.2;
            dy += sin(angle * DEGTORAD) * 0.2;
        }
        else {
            dx *= 0.99;
            dy *= 0.99;
        }
        // limit speed to 15
        int maxSpeed = 15;
        float speed = sqrt(dx * dx + dy * dy);
        if (speed > maxSpeed){
            dx *= maxSpeed / speed;
            dy *= maxSpeed / speed;
        }
        // The x position adds the value of dx
        x += dx;
        // The y position adds the value of dy
        y += dy;
        // These if statements makes sure that the UFO stays on the screen and if it goes out of the screem that it will come back on the opposite side
        if (x > W) {
            x = 0;
        }
        if (x < 0) {
            x = W;
        }
        if (y > H) {
            y = 0;
        }
        if (y < 0) {
            y = H;
        }
    }
};

// This is for the UFO class
class UFO : public Entity {
public:
    // This is here to allow the sound to play when the UFO appears
    sf::Sound ufoSound;
    // This is for the constructor
    UFO(Texture& t, SoundBuffer& buffer) {
        name = "UFO";
        // This is for constant horizontal speed
        dx = 4;
        // This allows no vertical movement
        dy = 0;
        // Set the UFO texture
        anim = Animation(t, 0, 0, 64, 64, 1, 0);
        // Setup sound
        ufoSound.setBuffer(buffer);
        // This plays sound when the UFO appears
        ufoSound.play();
    }

    ///////////////////////////////////////////
    //
    // Description: This function will update the UFO's position, speed, and make sure that if the UFO leaves the screen then its life also gets set to 0 and destroyed
    // Inputs: It takes in the UFO's position, speed, and make sure that if the UFO leaves the screen then its life also gets set to 0 and destroyed.
    // Outputs: Does not output anything, rather it takes in the UFO's position, speed, and make sure that if the UFO leaves the screen then its life also gets set to 0 and destroyed
    //
    ///////////////////////////////////////////

    void update() override {
        // The x position adds the value of dx
        x += dx;
        // These if statements makes sure that the UFO stays on the screen and if it goes out of the screem that it will come back on the opposite side
        if (x > W) {
            // This will end life when UFO leaves the screen
            life = false;
            // This will stop the sound of the UFO
            ufoSound.stop();
        }
    }
};

// This is for the Heart or lives class
class Heart : public Entity {
public:
    // This is for the constructor for lives
    Heart(Texture& t) {
        name = "Heart";
        // No speed
        dx = 0;
        // No speed
        dy = 0;
        // Set the UFO texture
        anim = Animation(t, 300, 625, 64, 64, 1, 0);
    }
};

// This checks if two objects collide or not which is used later on to see if both objects now need to be destroyed.
bool isCollide(Entity *a, Entity *b) {
    return (b->x - a->x) * (b->x - a->x) +
           (b->y - a->y) * (b->y - a->y) <
           (a->R + b->R) * (a->R + b->R);
}

// This is where the program will run

int main() {
    // This is used for randomness
    srand(time(0));
    RenderWindow app(VideoMode(W, H), "Asteroids!");
    // Makes sure game will not go any faster than 60 frames per second
    app.setFramerateLimit(60);
    // This initializes the images to be used
    Texture t1, t2, t3, t4, t5, t6, t7, t8,t9;

    // Sound Section
    // Sound Citation: Cartoon sci-fi UFO tractor beam, beaming up by Zapsplat, https://www.zapsplat.com/music/bright-beep-clink/, Licencse: Free for peronal use.
    // This checks if it is unable to load the gem matching sound
    sf::SoundBuffer ufoBuffer;
    if (!ufoBuffer.loadFromFile("Sound/UFOsound.ogg")) {
        return EXIT_FAILURE; // Exit if loading fails
    }

    // Part of personal addition adding sound for when the player or bullet hits the asteroid
    sf::SoundBuffer asteroidBuffer;
    if (!asteroidBuffer.loadFromFile("Sound/Asteroid.ogg")) {
        return EXIT_FAILURE;
    }
    sf::Sound asteroidSound;
    asteroidSound.setBuffer(asteroidBuffer);
    // Sound Citation: Bicycle impact, crash, hits metal fence or wall by Zapsplat, https://www.zapsplat.com/music/bicycle-impact-crash-hits-metal-fence-or-wall/, Licencse: Free for personal use.

    // Part of personal addition added sound for when the user shoots a bullet
    sf::SoundBuffer bulletBuffer;
    if (!bulletBuffer.loadFromFile("Sound/Bullet.ogg")) {
        return EXIT_FAILURE;
    }
    sf::Sound bulletSound;
    bulletSound.setBuffer(bulletBuffer);

    // This checks if it is unable to load the spaceship image
    if (!t1.loadFromFile("images/spaceship.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the background image
    if (!t2.loadFromFile("images/background.jpg")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the explosions type C image
    if (!t3.loadFromFile("images/explosions/type_C.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the rock image
    if (!t4.loadFromFile("images/rock.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the blue fire image
    if (!t5.loadFromFile("images/fire_blue.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the small rock image
    if (!t6.loadFromFile("images/rock_small.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the explosions type B image
    if (!t7.loadFromFile("images/explosions/type_B.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the UFO image
    if (!t8.loadFromFile("images/UFO6.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This enables smoothing for the UFO texture
    t8.setSmooth(true);
    // UFO Image Citation: By: shareIcon.net, Website: https://www.shareicon.net/science-fiction-transportation-alien-transport-extraterrestrial-ufo-spaceship-809895 Licence: Free for personal use

    // This checks if it is unable to load the Hearts for lives image
    if (!t9.loadFromFile("images/Heart.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This enables smoothing for the Heart texture
    t9.setSmooth(true);
    // Heart Image Citation: By: vectorstock.com, Website: https://www.vectorstock.com/royalty-free-vector/heart-game-pixel-figure-isolated-icon-vector-10461044 Licence: Free for personal use

    t1.setSmooth(true);
    t2.setSmooth(true);

    // This is creates srite for background
    Sprite background(t2);
    // These are all the animations for all the objects used in the game
    Animation sExplosion(t3, 0, 0, 256, 256, 48, 0.5);
    Animation sRock(t4, 0, 0, 64, 64, 16, 0.2);
    Animation sRock_small(t6, 0, 0, 64, 64, 16, 0.2);
    Animation sBullet(t5, 0, 0, 32, 64, 16, 0.8);
    Animation sPlayer(t1, 40, 0, 40, 40, 1, 0);
    Animation sPlayer_go(t1, 40, 40, 40, 40, 1, 0);
    Animation sExplosion_ship(t7, 0, 0, 192, 192, 64, 0.5);
    Animation sUFO(t8, 1, 0, 64, 64, 1, 0);
    //Animation sHeart(t9,300,625,64,64,3,0);

    std::list<Entity *> entities;

    // This is here to see if there are less that 15 asteroids on the screen at once
    for (int i = 0; i < 15; i++) {
        asteroid *a = new asteroid();
        a->settings(sRock, rand() % W, rand() % H, rand() % 360, 25);
        // This adds the asteroid object to the list of game entities
        entities.push_back(a);
    }
    // This creates a new player object dynamically
    player *p = new player();
    // This initializes the player object with specific settings
    p->settings(sPlayer, 200, 200, 0, 20);
    // This adds the player object to the list of game entities
    entities.push_back(p);

    // Time variable to control UFO appearance delay
    sf::Clock ufoClock;
    // Boolean statement if the UFO is visable
    bool ufoVisible = false;
    UFO* ufo = nullptr;

    // Score for the user
    int playerScore = 0;

    // This is apart of personal addition where I display all their hearts or lives
    int lives = 5;

    // Added font for score
    // Font Citation: Begok v15 Font by Carlos Matteoli a.k.a. Qbotype Fonts, https://www.facebook.com/qbotypefonts/, License: Free for personal use.
    sf::Font font;
    if (!font.loadFromFile("Alien.ttf"))
    {
        return EXIT_FAILURE; // Exit if loading fails
    }

    // Added font for game over text
    // Font Citation: The Bold Font by Pindarots, https://www.1001freefonts.com/the-bold-font.font, License: Free
    sf::Font font2;
    if (!font2.loadFromFile("GameOver.ttf"))
    {
        return EXIT_FAILURE; // Exit if loading fails
    }

    // This section is part of personal addition of score and font
    // This is for the score text
    sf::Text scoreText;
    // This will select the font
    scoreText.setFont(font);
    // This will set the character size
    scoreText.setCharacterSize(30);
    // This will move the font more to the left of the screen and down
    scoreText.setPosition(175,625);
    // This sets the color
    scoreText.setFillColor(sf::Color::Red);
    // This sets the text style
    scoreText.setStyle(sf::Text::Bold | sf::Text::Underlined);

    // This section is part of personal addition of lives with font
    // This is for the score text
    sf::Text livesText;
    // This will select the font
    livesText.setFont(font);
    // This will set the character size
    livesText.setCharacterSize(30);
    // This will move the font more to the left of the screen and down
    livesText.setPosition(800,625);
    // This sets the color
    livesText.setFillColor(sf::Color::Red);
    // This sets the text style
    livesText.setStyle(sf::Text::Bold | sf::Text::Underlined);

    // This section is part of personal addition of Game Over text with font
    // This is for the score text
    sf::Text gameOverText;
    // This will select the font
    gameOverText.setFont(font2);
    // This will set the character size
    gameOverText.setCharacterSize(90);
    // This will move the font more to the left of the screen and down
    gameOverText.setPosition(300,20);
    // This sets the color
    gameOverText.setFillColor(sf::Color::Red);
    // This sets the text style
    gameOverText.setStyle(sf::Text::Bold | sf::Text::Underlined);

    // This will be used for the game over text when all lives are lost
    bool gameOver = false;

    /////main loop/////
    while (app.isOpen()) {
        // This is used to see the interaction between keys
        Event event;
        while (app.pollEvent(event)) {
            // This will check if the app is closed
            if (event.type == Event::Closed) {
                // This will close the app if the app is closed
                app.close();
            }
            // This will check if the spacebar is clicked to then shoot a bullet
            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::Space) {
                    // This creates the bullet
                    bullet *b = new bullet();
                    // This will send the bullet in the direction that the player is facing
                    b->settings(sBullet, p->x, p->y, p->angle, 10);
                    entities.push_back(b);
                    // Part of personal addition, when the user hits spacebar and a bullet is shot, then a sound is played
                    bulletSound.play();
                }
            }
            // This will add a countdown timer and a restart button part of personal addition
            if (event.type == Event::KeyPressed) {
                // Checks if the user clicks R and if the game is over
                if (event.key.code == Keyboard::R && gameOver == true) {
                    // Resets the gameOver boolean back to false
                    gameOver = false;
                    // Resets score back to 0
                    playerScore = 0;
                    // Resets lives to 5
                    lives = 5;
                    // This is here to see if there are less that 15 asteroids on the screen at once
                    for (int i = 0; i < 15; i++) {
                        asteroid *a = new asteroid();
                        a->settings(sRock, rand() % W, rand() % H, rand() % 360, 25);
                        entities.push_back(a);
                    }
                }
            }
        }

        // Part of personal addition allows the use of W,A,D for movement as well as the original. 'W' is up, 'A' is left, and 'D' is right
        // Only allow movement if player has all lives and game is not over
        if (gameOver == false) {
            // To thrust, either W or Up will allow thrust
            if (Keyboard::isKeyPressed(Keyboard::W) || Keyboard::isKeyPressed(Keyboard::Up)) {
                p->thrust = true;
            }
            // If the user does not click up or W no thrust will happen
            else {
                p->thrust = false;
            }

            // To move left, either A or left will allow movement left
            if (Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::Left)) {
                p->angle -= 3;
            }

            // To move left, either D or right will allow movement right
            if (Keyboard::isKeyPressed(Keyboard::D) || Keyboard::isKeyPressed(Keyboard::Right)) {
                p->angle += 3;
            }
        }

        // This create a sprite for the heart
        sf::Sprite heartSprite;
        // This sets the heart texture
        heartSprite.setTexture(t9);
        // This sets the heart position to be right by the lives text to indicate the amount of lives they have
        heartSprite.setPosition(980,615);

        // All the normal code to play the game only works if game is not over
        if (gameOver == false) {
            // This will display the score which is apart of personal addition
            scoreText.setString("score: " + std::to_string(playerScore));

            // This will display the lives which is apart of personal addition
            livesText.setString("lives: " + std::to_string(lives));

            // This will spawn a UFO with random delays between 5 seconds
            if (!ufoVisible && ufoClock.getElapsedTime().asSeconds() > 5) {
                ufoVisible = true;
                // Calls the constructor
                ufo = new UFO(t8, ufoBuffer);
                // This sets initial position of the UFO
                ufo->settings(sUFO, 0, rand() % (H-50), 0, 30);
                // This adds the UFO object to the list of game entities
                entities.push_back(ufo);
                // This resets timer for the next UFO
                ufoClock.restart();
            }

            // If UFO is destroyed or goes off the screen, the it resets the flag
            if (ufo && ufo->life == false) {
                // This allows a new UFO to spawn
                ufoVisible = false;
            }

            // This will check if the UFO collides with a player or bullet to then get destroyed
            for (auto a: entities) {
                for (auto b: entities) {
                    // This is for the collision detection between the UFO and bullet
                    if (a->name == "UFO" && b->name == "bullet") {
                        if (isCollide(a, b)) {
                            // UFO is destroyed
                            a->life = false;
                            // Bullet is destroyed
                            b->life = false;
                            // If UFO collides with player bullet, then score will add 3
                            playerScore += 3;
                            // Creates a new Entity
                            Entity* e = new Entity();
                            // Creates explosion
                            e->settings(sExplosion, a->x, a->y);
                            e->name = "explosion";
                            // This adds the explosion object to the list of game entities
                            entities.push_back(e);
                            // This hides the UFO after collision
                            ufoVisible = false;
                            // This will stop the UFO sound when it it collides with a bullet
                            ufo->ufoSound.stop();
                        }
                    }

                    // This is to check if the UFO and player collide and will get rid of both objects
                    if (a->name == "UFO" && b->name == "player") {
                        if (isCollide(a, b)) {
                            // THe UFO is destroyed
                            a->life = false;
                            // This will reset the players position
                            p->settings(sPlayer, W / 2, H / 2, 0, 20);
                            // This resets the players velocity in x direction to 0
                            p->dx = 0;
                            // This resets the players velocity in y direction to 0
                            p->dy = 0;
                            // If UFO collides with player, then score will add 3
                            playerScore += 3;
                            // Create a new entity object to represent an explosion
                            Entity* e = new Entity();
                            // This initializes the explosion entity with the appropriate animation
                            e->settings(sExplosion, a->x, a->y);
                            // This sets name to explosion
                            e->name = "explosion";
                            // This adds the explosion entity to the list of game entitis to be updated and drawn
                            entities.push_back(e);
                            // This hides the UFO after collision
                            ufoVisible = false;
                            // Take away a life if player runs into UFO
                            if (lives > 0) {
                                lives -= 1;
                            }
                            // This will stop the UFO sound when it it collides with a player
                            ufo->ufoSound.stop();
                        }
                    }
                }
            }

            for (auto a: entities) {
                for (auto b: entities) {
                    // If the asteroid collides with a bullet, then the asteroid will explode and delete asteroid and make a new Entity
                    if (a->name == "asteroid" && b->name == "bullet") {
                        if (isCollide(a, b)) {
                            // Sets asteroid life to false
                            a->life = false;
                            // Sets bullet lie to false
                            b->life = false;
                            // If asteroid collides with player bullet, then score will add 1
                            playerScore += 1;
                            // Create a new entity object to represent an explosion
                            Entity *e = new Entity();
                            // This initializes the explosion entity with the appropriate animation
                            e->settings(sExplosion, a->x, a->y);
                            // This sets name to explosion
                            e->name = "explosion";
                            // This adds the explosion entity to the list of game entitis to be updated and drawn
                            entities.push_back(e);
                            // This will loop twice when an asteroid is hit to make two smaller asteroids
                            for (int i = 0; i < 2; i++) {
                                // Checks radius is 15, to see if it need to be broken into smaller pieces or not
                                if (a->R == 15) {
                                    continue;
                                }
                                // Create a new asteroid entity
                                Entity *e = new asteroid();
                                // Set up the new asteroid entity with different properties
                                e->settings(sRock_small, a->x, a->y, rand() % 360, 15);
                                // This adds the newly created small asteroid to the list of entities
                                entities.push_back(e);
                                // This will play the sound part of personal addition
                                asteroidSound.play();
                            }
                        }
                    }
                    // If the player collides with an astoroid, then the asteroid will explode and delete asteroid and make a new Entity
                    if (a->name == "player" && b->name == "asteroid") {
                        if (isCollide(a, b)) {
                            // Sets asteroid life to false
                            b->life = false;
                            // If player collides with asteroid, then score will add 1
                            playerScore += 1;
                            // Creates new explosion entity
                            Entity *e = new Entity();
                            // Uses the settings for the explosion
                            e->settings(sExplosion_ship, a->x, a->y);
                            // This uses the name explosion
                            e->name = "explosion";
                            // This adds the entity to the list of entities
                            entities.push_back(e);
                            // Take away a life if player runs into asteroid
                            if (lives > 0) {
                                lives -= 1;
                            }
                            // Changes the settings of the player
                            p->settings(sPlayer, W / 2, H / 2, 0, 20);
                            // This resets the players velocity in x direction to 0
                            p->dx = 0;
                            // This resets the players velocity in y direction to 0
                            p->dy = 0;
                            // This will play the sound, part of personal addition
                            asteroidSound.play();
                        }
                    }
                }
            }

            // This checks if the player's thrust is active
            if (p->thrust) {
                // If thrust is active, set the player's animation to "go" (indicating movement)
                p->anim = sPlayer_go;
            }
            // This checks is thrust is not active then sets default state
            else {
                p->anim = sPlayer;
            }

            // This iterates through all entities in the 'entities' list
            for (auto e: entities) {
                // This checks if entity is type explosion and it will use the animation and destory the life of the entity back to 0
                if (e->name == "explosion") {
                    if (e->anim.isEnd()) {
                        e->life = 0;
                    }
                }
            }

            // This is the block of code that randomly adds asteroids to the game
            // if (rand() % 150 == 0) {
            //     asteroid *a = new asteroid();
            //     a->settings(sRock, 0, rand() % H, rand() % 360, 25);
            //     entities.push_back(a);
            // }

            // When all the asteroids are destroyed, program should create 15 new asteroids
            if (asteroid::getCount() == 0)
            {
                // This is to allow 15 asteroids on the screen at once
                for (int i = 0; i < 15; i++)
                {
                    // This creates the asteroid
                    asteroid *a = new asteroid();
                    // This will randomly spawn asteroids around the screen
                    a->settings(sRock, rand() % W, rand() % H, rand() % 360, 25);
                    // This adds the asteroid to the list of entities
                    entities.push_back(a);
                }
            }

            // i is an entity pointer iterator, entities.begin returns an itereator of the linked list type, and entities.end is an iterator pointing the theoretical last element after the last element in list. It is like a nulptr
            for (auto i = entities.begin(); i != entities.end();) {
                // e is a pointer to an entity, and i is an entity pointer iterator containing a value
                Entity *e = *i;
                // e is a pointer to an entity using polymorphism to update
                e->update();
                // This calls the animations to the entities
                e->anim.update();
                // erases and returns position one iterator next if the pointer to entity is false
                if (e->life == false) {
                    i = entities.erase(i);
                    // dealocating memory for safe code
                    delete e;
                }
                else {
                    i++;
                }
            }
        }

        // Part of personal addition checking if the lives at 0 to then display game over screen
        if (lives == 0) {
            // This sets the game over to true
            gameOver = true;
            // Make player stop moving at all
            p->thrust = 0;
            // Sets the Game Over Text and display their score and tell them to click R to reset the game. Part of personal addition
            gameOverText.setString( "Game Over! \n Your Score: " + std::to_string(playerScore) + "\n Click 'R' To \n Restart Game, \n Remove Text, \n And Get A \n Higher Score! \n ");
            // This hides all asteroids, UFO, bullets, and explosion when the game is over
            for (auto& e : entities) {
                if (e->name == "asteroid" || e->name == "UFO" || e->name == "bullet" || e->name == "explosion" ) {
                    // This disables the asteroids, UFO, bullets, and explosion
                    e->life = false;
                }
            }
            // Stops the sound of the bullet if the user hits spacebar when the game is over
            bulletSound.stop();
        }

        // This will clear the previous frame
        app.clear();
        //////draw//////
        app.draw(background);
        // This will draw everything in this one for loop
        for (auto i: entities) {
            i->draw(app);
        }
        // This will draw the score
        if (gameOver == false) {
            app.draw(scoreText);
        }
        // This will draw the lives
        if (gameOver == false) {
            app.draw(livesText);
        }
        // this draws the heart image
        if (gameOver == false) {
            app.draw(heartSprite);
        }
        // This adds the game over text
        if (gameOver == true) {
            app.draw(gameOverText);
        }
        // This will display the game
        app.display();
    }
    // This makes sure code executes properly
    return 0;
}