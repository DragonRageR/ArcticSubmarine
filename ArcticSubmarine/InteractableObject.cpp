#include "InteractableObject.h"
#include <cmath>
#include <iostream>

InteractableObject::InteractableObject() : sprite(texture), outlineSprite(outlineTexture) {
    isHovered = false;
    vibrationIntensity = 0.0f;
}

void InteractableObject::setup(std::string imagePath, sf::Vector2f position, float scale) {
    if (!texture.loadFromFile(imagePath)) {
        std::cerr << "ERROR: Failed to load " << imagePath << std::endl;
        return;
    }

    (void)texture.generateMipmap();
    texture.setSmooth(false);  // Вимикаю згладжування

    sf::Vector2u size = texture.getSize();
    std::cout << "DEBUG: Loaded " << imagePath
        << " | Size: " << size.x << " x " << size.y << std::endl;

    sprite.setTexture(texture, true);
    sprite.setScale({ scale, scale });
    sprite.setPosition(position);

	// Центрування точки прив'язки
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({ bounds.size.x / 2.f, bounds.size.y / 2.f });

    sf::Image originalImage = texture.copyToImage();

    //створюю маску для обводки
    sf::Image maskImage;
    maskImage.resize(originalImage.getSize(), sf::Color::Transparent);

    for (unsigned int y = 0; y < originalImage.getSize().y; ++y) {
        for (unsigned int x = 0; x < originalImage.getSize().x; ++x) {
            // Якщо піксель в оригіналі не прозорий
            if (originalImage.getPixel({ x, y }).a > 0) {
                maskImage.setPixel({ x, y }, sf::Color::White);
            }
        }
    }

    // Завантажуємо білу маску в текстуру обводки
    outlineTexture.loadFromImage(maskImage);
    outlineTexture.setSmooth(true); // Додає згладжування

    outlineSprite.setTexture(outlineTexture, true);
    outlineSprite.setColor(sf::Color::Yellow);

    // Копію. параметри трансформації
    outlineSprite.setOrigin(sprite.getOrigin());
    outlineSprite.setPosition(sprite.getPosition());
    outlineSprite.setScale(sprite.getScale());
}
void InteractableObject::update(sf::Vector2f playerPos) {
    sf::Vector2f myPos = sprite.getPosition();

    float dx = playerPos.x - myPos.x;
    float dy = playerPos.y - myPos.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance < 100.f) {
        isHovered = true;
    }
    else {
        isHovered = false;
    }
}

void InteractableObject::draw(sf::RenderWindow& window) {
    sf::Vector2f originalPos = sprite.getPosition();

    // Якщо є вібрація - зсуваю спрайт на випадкову величину
    if (vibrationIntensity > 0.0f) {
        float offsetX = ((rand() % 100) / 50.f - 1.f) * vibrationIntensity;
        float offsetY = ((rand() % 100) / 50.f - 1.f) * vibrationIntensity;
        sprite.setPosition({ originalPos.x + offsetX, originalPos.y + offsetY });
    }
    
    
	// Малюю обводку
    if (isHovered) {
        outlineSprite.setRotation(sprite.getRotation());
        outlineSprite.setColor(sf::Color::Yellow);

        float offset = 3.0f;

        sf::Vector2f currentPos = outlineSprite.getPosition();

        // Малюю 4 рази зі зсувом
        sf::Vector2f offsets[4] = {
            {-offset, 0}, {offset, 0}, // Вліво, Вправо
            {0, -offset}, {0, offset}  // Вгору, Вниз
        };

        for (int i = 0; i < 4; i++) {
            outlineSprite.setPosition(originalPos + offsets[i]);
            window.draw(outlineSprite);
        }
        outlineSprite.setPosition(currentPos);
    }

    window.draw(sprite);
    sprite.setPosition(originalPos);
}