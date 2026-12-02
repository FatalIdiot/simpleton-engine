#pragma once

#include "simpleton/managers/iWindowManager.hpp"
#include "simpleton/managers/iEventManager.hpp"
#include "simpleton/managers/iInputManager.hpp"
#include "simpleton/managers/iResourceManager.hpp"
#include "simpleton/managers/iRenderManager.hpp"

#include <memory>
#include <string>

namespace Simpleton {
    class CApp {
        public:
            CApp() = delete;
            CApp(unsigned int wWidth, unsigned int wHeight, std::string windowName);
            virtual ~CApp();

            void Run();
            // Set flag to break engine internal and external loops in Run()
            void Shutdown();
            // Set flag to break engine internal loop in Run()
            void Restart();

            unsigned int GetFPS();

            std::shared_ptr<IWindowManager> mWindowManager;
            std::shared_ptr<IEventManager> mEventManager;
            std::shared_ptr<IInputManager> mInputManager;
            std::shared_ptr<IResourceManager> mResourceManager;
            std::shared_ptr<IRenderManager> mRenderManager;
            
        protected:
            virtual void OnInit();
            virtual void OnUpdate(float dt);
            virtual void OnRender();
            virtual void OnDestroy();

        private:
            struct AppImpl;
            std::unique_ptr<AppImpl> mpImplem;
    };
}