#include "appConfigs.hpp"

#include "simpleton/cApp.hpp"
#include "./AppImpl.hpp"
#include "../util/cLog.hpp"
#include "./cDependencyResolver.hpp"

#include "../managers/cWindowManager.hpp"
#include "../managers/cEventManager.hpp"
#include "../managers/cInputManager.hpp"
#include "../managers/cResourceManager.hpp"
#include "../managers/render/cOpenGLRenderManager.hpp"

#include "simpleton/events/cEventSecondPassed.hpp"

namespace Simpleton {
    CApp::CApp(unsigned int wWidth, unsigned int wHeight, std::string windowName) {
        mpImplem = std::make_unique<AppImpl>();
        mpImplem->wWidth = wWidth;
        mpImplem->wHeight = wHeight;
        mpImplem->windowName = windowName;

        mpImplem->logger = std::make_shared<CLogger>();
        *mpImplem->logger << "Engine constructor...\n";
        
        mpImplem->windowManager = std::make_shared<CWindowManager>();
        mWindowManager = mpImplem->windowManager;
        mpImplem->eventManager = std::make_shared<CEventManager>();
        mEventManager = mpImplem->eventManager;
        mpImplem->inputManager = std::make_shared<CInputManager>();
        mInputManager = mpImplem->inputManager;
        mpImplem->resourceManager = std::make_shared<CResourceManager>();
        mResourceManager = mpImplem->resourceManager;
        mpImplem->renderManager = std::make_shared<COpenGLRenderManager>();
        mRenderManager = mpImplem->renderManager;

        mpImplem->depResolver = std::make_shared<CDependencyResolver>(
            mpImplem->logger, mpImplem->windowManager, mpImplem->eventManager, mpImplem->resourceManager
        );
    };
    CApp::~CApp() {};

    bool CApp::OnInit() {
        *mpImplem->logger << "Engine init...\n";
        mpImplem->isInternalRunning = true; 

        mpImplem->windowManager->OnInit(mpImplem->wWidth, mpImplem->wHeight, mpImplem->windowName, mpImplem->depResolver);
        glfwSetWindowUserPointer(mpImplem->windowManager->GetWindow(), mpImplem->depResolver.get());
        mpImplem->eventManager->OnInit(mpImplem->depResolver);
        mpImplem->inputManager->OnInit(mpImplem->depResolver);
        mpImplem->resourceManager->OnInit(mpImplem->depResolver);
        mpImplem->renderManager->OnInit(mpImplem->depResolver);

        mpImplem->eventManager->RegisterHandler(mpImplem->inputManager.get());

        mpImplem->gameLoopTimer.Start();
        mpImplem->fpsTimer.Start();

        return true;
    };

    void CApp::OnDestroy() {
        *mpImplem->logger << "Engine destroy...\n";
        mpImplem->renderManager->OnDestroy();
        mpImplem->resourceManager->OnDestroy();
        mpImplem->inputManager->OnDestroy();
        mpImplem->eventManager->OnDestroy();
        mpImplem->windowManager->OnDestroy();

        mpImplem->gameLoopTimer.Clear();
        mpImplem->fpsTimer.Clear();
    };

    void CApp::OnUpdate(float dt) {
        mpImplem->eventManager->OnUpdate();
    }

    void CApp::OnRender() {}

    void CApp::Shutdown() {
        *mpImplem->logger << "Shutting engine down...\n";
        mpImplem->isExternalRunning = false;
        mpImplem->isInternalRunning = false;
    }

    void CApp::Restart() {
        *mpImplem->logger << "Restarting engine...\n";
        mpImplem->isInternalRunning = false;
    }

    unsigned int CApp::GetFPS() {
        return mpImplem->framesPerSecond;
    }

    void CApp::Run() {
        // External loop - used to restart engine without killing the process
        while(mpImplem->isExternalRunning) {
            CApp::OnInit();
            OnInit();
            
            while(mpImplem->isInternalRunning) {
                mpImplem->tickTimeAccumulator += mpImplem->gameLoopTimer.Elapsed();
                if(mpImplem->tickTimeAccumulator > gMaxTicksTime)
                    mpImplem->tickTimeAccumulator = gMaxTicksTime;

                while(mpImplem->tickTimeAccumulator > gTickTime) {
                    CApp::OnUpdate(gTickTime);
                    OnUpdate(gTickTime);
                    
                    mpImplem->tickTimeAccumulator -= gTickTime;
                }

                mpImplem->renderManager->PrepareFrame();
                CApp::OnRender();
                OnRender();
                mpImplem->renderManager->RenderFrame();

                mpImplem->fpsCount++;
                mpImplem->engineTicks++;
                if(mpImplem->fpsTimer.GetPassedTime() >= 1.0f) {
                    mpImplem->framesPerSecond = mpImplem->fpsCount;
                    mpImplem->fpsCount = 0;
                    mpImplem->fpsTimer.Restart();

                    mpImplem->eventManager->CastEvent(CEventSecondPassed{});
                }
            }
            
            OnDestroy();
            CApp::OnDestroy();
        }
    }
}