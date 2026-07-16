#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <omp.h> // Header wajib untuk OpenMP

// Struktur Data Partikel
struct Particle {
    float x, y;
    float vx, vy;
    float lifetime;
    float max_lifetime;
};

// Fungsi Mereset Partikel (Diubah untuk semburan roket ke bawah)
void resetParticle(Particle& p, float startX, float startY) {
    // Lebar semburan dari mesin roket (sekitar 30 pixel)
    p.x = startX + (rand() % 30 - 15);
    p.y = startY + (rand() % 10 - 5);

    // vx: Menyebar sedikit ke samping (turbulensi horizontal)
    p.vx = static_cast<float>(rand() % 100 - 50); // -50 hingga 50 px/detik

    // vy: Menyembur kencang ke BAWAH (Y Positif)
    p.vy = 300.0f + static_cast<float>(rand() % 300); // 300 hingga 600 px/detik

    // Umur partikel (0.5 hingga 1.5 detik)
    p.max_lifetime = (rand() % 100) / 100.0f + 0.5f;
    p.lifetime = p.max_lifetime;
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(800, 600), "Simulasi Roket Paralel");

    // Konfigurasi Partikel (15.000 partikel agar sangat padat)
    const int NUM_PARTICLES = 15000;
    std::vector<Particle> particles(NUM_PARTICLES);
    sf::VertexArray particleVertices(sf::Points, NUM_PARTICLES);

    // Posisi Mesin Roket (Tengah atas layar)
    float sourceX = 400.0f;
    float sourceY = 250.0f; // Y = 250 agar api punya ruang panjang ke bawah

    for (int i = 0; i < NUM_PARTICLES; ++i) {
        resetParticle(particles[i], sourceX, sourceY);
        particles[i].lifetime = static_cast<float>(rand() % 100) / 100.0f * particles[i].max_lifetime;
    }

    // MEMUAT FONT
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/consola.ttf")) {
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    }

    // TEKS AWAL
    sf::Text startText("CLICK TO IGNITE ROCKET", font, 28);
    startText.setFillColor(sf::Color(200, 200, 200));
    sf::FloatRect textRect = startText.getLocalBounds();
    startText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    startText.setPosition(sf::Vector2f(400.0f, 400.0f)); // Ditaruh di bawah roket

    sf::Text titleText("Smooth Thermodynamics & Particle Turbulence", font, 16);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(10.f, 30.f);

    sf::Text fpsText("0 FPS", font, 16);
    fpsText.setFillColor(sf::Color::Red);
    fpsText.setPosition(10.f, 10.f);

    // ==========================================
    // MEMBUAT BENTUK ROKET DENGAN SFML SHAPES
    // ==========================================
    // Badan Roket (Kotak Abu-abu)
    sf::RectangleShape rocketBody(sf::Vector2f(40, 100));
    rocketBody.setOrigin(20, 50);
    rocketBody.setFillColor(sf::Color(200, 200, 200));

    // Moncong Roket (Segitiga Merah)
    sf::ConvexShape rocketNose(3);
    rocketNose.setPoint(0, sf::Vector2f(20, 0));
    rocketNose.setPoint(1, sf::Vector2f(40, 40));
    rocketNose.setPoint(2, sf::Vector2f(0, 40));
    rocketNose.setOrigin(20, 40);
    rocketNose.setFillColor(sf::Color(200, 50, 50));

    // Sirip Kiri (Segitiga Merah)
    sf::ConvexShape finLeft(3);
    finLeft.setPoint(0, sf::Vector2f(20, 0));
    finLeft.setPoint(1, sf::Vector2f(20, 50));
    finLeft.setPoint(2, sf::Vector2f(0, 50));
    finLeft.setOrigin(20, 0);
    finLeft.setFillColor(sf::Color(200, 50, 50));

    // Sirip Kanan (Segitiga Merah)
    sf::ConvexShape finRight(3);
    finRight.setPoint(0, sf::Vector2f(0, 0));
    finRight.setPoint(1, sf::Vector2f(20, 50));
    finRight.setPoint(2, sf::Vector2f(0, 50));
    finRight.setOrigin(0, 0);
    finRight.setFillColor(sf::Color(200, 50, 50));
    // ==========================================

    bool isIgnited = false;
    sf::Clock clock;
    sf::Clock fpsClock;
    int frameCount = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // CEK KLIK MOUSE UNTUK MENYALAKAN ROKET
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    isIgnited = true;
                }
            }
        }

        // dt (Delta Time) agar gerakan mulus walau FPS naik turun
        float dt = clock.restart().asSeconds();

        // JIKA DIKLIK, HITUNG FISIKA API (PARALEL)
        if (isIgnited) {
#pragma omp parallel for
            for (int i = 0; i < NUM_PARTICLES; ++i) {
                particles[i].lifetime -= dt;

                if (particles[i].lifetime <= 0.0f) {
                    resetParticle(particles[i], sourceX, sourceY);
                }

                // Update posisi dikali dt agar mulus
                particles[i].x += particles[i].vx * dt;
                particles[i].y += particles[i].vy * dt;

                particleVertices[i].position = sf::Vector2f(particles[i].x, particles[i].y);

                // Warna Api: Putih (Pangkal) -> Kuning -> Merah -> Hitam (Ujung)
                float ratio = particles[i].lifetime / particles[i].max_lifetime;
                sf::Uint8 alpha = static_cast<sf::Uint8>(255 * ratio);

                if (ratio > 0.6f) { // Bagian pangkal sangat terang (seperti di foto)
                    particleVertices[i].color = sf::Color(255, 255, static_cast<sf::Uint8>(255 * (ratio - 0.6f) / 0.4f), alpha);
                }
                else if (ratio > 0.2f) {
                    particleVertices[i].color = sf::Color(255, static_cast<sf::Uint8>(255 * (ratio - 0.2f) / 0.4f), 0, alpha);
                }
                else {
                    particleVertices[i].color = sf::Color(static_cast<sf::Uint8>(255 * (ratio / 0.2f)), 0, 0, alpha);
                }
            }
        }

        frameCount++;
        if (fpsClock.getElapsedTime().asSeconds() >= 1.0f) {
            fpsText.setString(std::to_string(frameCount) + " FPS");
            frameCount = 0;
            fpsClock.restart();
        }

        // ==========================================
        // MENGATUR POSISI DAN GETARAN ROKET
        // ==========================================
        float drawRocketX = 400.0f;
        float drawRocketY = 200.0f;

        if (isIgnited) {
            // Memberikan efek getaran acak (shake) +- 2 pixel saat mesin menyala
            drawRocketX += static_cast<float>(rand() % 5 - 2);
            drawRocketY += static_cast<float>(rand() % 5 - 2);
        }

        // Terapkan posisi ke semua bagian roket
        rocketBody.setPosition(drawRocketX, drawRocketY);
        rocketNose.setPosition(drawRocketX, drawRocketY - 50);
        finLeft.setPosition(drawRocketX - 20, drawRocketY + 10);
        finRight.setPosition(drawRocketX + 20, drawRocketY + 10);

        // ==========================================
        // RENDER KE LAYAR
        // ==========================================
        window.clear(sf::Color::Black);

        // Selalu gambar roketnya
        window.draw(rocketBody);
        window.draw(rocketNose);
        window.draw(finLeft);
        window.draw(finRight);

        if (!isIgnited) {
            window.draw(startText); // Gambar teks jika belum diklik
        }
        else {
            window.draw(particleVertices); // Gambar api dari roket
            window.draw(fpsText);
            window.draw(titleText);
        }

        window.display();
    }

    return 0;
}