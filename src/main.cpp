#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>

#include <vector>
#include <string>


// Interface for all components
class IComponent {
  public:
    virtual ~IComponent() { }

};


class Sprite2DComponent : public IComponent{
  public:
   Sprite2DComponent(std::string filepath) {
      m_texture.loadFromFile(filepath);
      m_sprite.setTexture(m_texture);
    }
   ~Sprite2DComponent() { }

   void Render(sf::RenderWindow& ref) {
    ref.draw(m_sprite);
   }

   private:
    sf::Texture m_texture;
    sf::Sprite  m_sprite;
};


class GameEntity{
  public:
    GameEntity(std::string name){
      m_name = name;
    };
    ~GameEntity(){};

    void SetPosition(float x, float y){
      m_x = x;
      m_y = y;
    }


    // Add a new component
    void AddSpriteComponent2d(std::string name){
      Sprite2DComponent sprite2dComponent("./assets/sprites/FemaleFrontIdle/000.png");
      m_components.push_back(sprite2dComponent);
    }

    // Walk through all of the "renderable" components
    void Render(){}



  private:
    float m_x, m_y;
    std::string m_name;
    std::vector<IComponent> m_components;
};


/* ----------- MAIN ------------------- */

int main() {
  sf::RenderWindow window(sf::VideoMode(1080, 920), "test window");

  Sprite2DComponent test("./assets/sprites/FemaleFrontIdle/000.png");

  float xPositsion = 0.0f;

  while (window.isOpen()) {
    sf::Event event;

    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed)
        window.close();
    }

    window.clear();
    test.Render(window);
    window.display();
  }
  return 0;
}
