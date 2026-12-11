// Game.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Engine.h"
#include "Core/File.h"
#include "Renderer/Font.h"
#include "Renderer/Text.h"
#include "Renderer/Shader.h"
#include "Renderer/VertexBuffer.h"
#include "Renderer/IndexBuffer.h"
#include "Renderer/Pipeline.h"
#include "Components/CameraComponent.h"
#include "Resources/ResourceManager.h"
#include "Framework/Scene.h"

#include <fmod.hpp>

#include <iostream>
#include <vector>
#include "SDL3/SDL.h"
#include <map>
#include <memory>
#include <random>
#include <fstream>

#define GLM_ENABLE_EXPERIMENTAL
//#define RTT
#define POST_PROCESS

using namespace nu;

int main() {
	SetWorkingDirectory("assets"); //Keep this at the top of main() to ensure the working directory is set before any assets are loaded

	//INITIALIZATION
    Engine::Get().Initialize();

	auto& renderer = Engine::Get().GetRenderer();

    auto colorTexture = std::make_shared<Texture>();
    auto depthTexture = std::make_shared<Texture>();

    colorTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );
	Resources().AddResource("render_texture", colorTexture);

    depthTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );

	Scene scene;
	scene.Load("scenes/scene_skybox.json");
    


    //MAIN LOOP
    bool quit = false;
    while (!quit) {

        //UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            Engine::Get().GetEditor().ProcessEvent(event);

            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
                quit = true;
            }
        }

        //ENGINE
        Engine::Get().Update();

        float dt = Engine::Get().GetTime().GetDeltaTime();
        float time = Engine::Get().GetTime().GetTime();

        //SCENE
        scene.Update(dt);

        //EDITOR
        Engine::Get().GetEditor().BeginFrame();
        Engine::Get().GetEditor().Update(scene);


        // RENDER
#ifdef RTT
        if (renderer.BeginFrame())
        {
            // render to texture
            scene.GetActorByName("CameraA")->SetActive(false);
            scene.GetActorByName("CameraB")->SetActive(true);
            scene.GetActorByName("Cube")->SetActive(false);

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            // render to screen
            scene.GetActorByName("CameraA")->SetActive(true);
            scene.GetActorByName("CameraB")->SetActive(false);
            scene.GetActorByName("Cube")->SetActive(true);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#elif defined(POST_PROCESS)
        if (renderer.BeginFrame())
        {
            // render to texture
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            // render to screen
            renderer.BeginRenderPass();
			scene.GetActorByName("PostProcess")->Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#else
        if (renderer.BeginFrame()) {
            renderer.BeginRenderPass();

            scene.Draw(renderer);

            Engine::Get().GetRenderer().EndRenderPass();
            Engine::Get().GetEditor().Draw(renderer);

            renderer.EndFrame();
        }
#endif
		//PRESENT
		renderer.Present();
    }

    //SHUTDOWN
    Engine::Get().Shutdown();


    return 0;
}