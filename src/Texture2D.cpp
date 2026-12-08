#include "Texture2D.hpp"
#include <stb_image.h>

#include <string>
#include <iostream>

Texture2D::Texture2D(const std::string& path, GLint wrapS)
{
    int channels;
    unsigned char* data = stbi_load(path.c_str(), &m_width, &m_height, &channels, 4);

    if (!data)
    {
        std::cerr << "Error al cargar '" << path << "': "
                  << stbi_failure_reason() << "\n";
        m_width  = 0;
        m_height = 0;
        return;
    }

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);

    m_id = textureID;
}

Texture2D::~Texture2D()
{
    if (m_id != 0) glDeleteTextures(1, &m_id);
}

void Texture2D::bind() const
{
    glBindTexture(GL_TEXTURE_2D, m_id);
}
