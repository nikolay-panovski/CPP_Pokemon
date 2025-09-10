#include "Scene.hpp"

Scene::Scene(std::string newID) : id(newID) { }

Scene::~Scene() { }

void Scene::AddGameObject(GameObject& object) {
    this->objsInScene.push_back(&object);
}

void Scene::RemoveGameObject(GameObject& object) {
    objsInScene.remove(&object);
    // OLD WRONG: using objsInScene.erase(std::remove) for this functionality leads to undefined behavior!! (see bottom of file)
}

void Scene::HandleEvent(sf::Event& event, sf::RenderWindow& window) {
    for (std::list<GameObject*>::iterator it = objsInScene.begin(); it != objsInScene.end(); it++) {
        (*it)->HandleEvent(event, window);
    }
}

/**
void Scene::Update() {
    for (std::list<GameObject*>::iterator it = objsInScene.begin(); it != objsInScene.end(); it++) {
        (*it)->Update();
    }
}
/**/

void Scene::Render(sf::RenderWindow& window) {
    for (auto it = objsInScene.begin(); it != objsInScene.end(); it++) {
        (*it)->Render(window);
    }
}

std::string Scene::GetIdentifier() const {
    return this->id;
}


// CASE STUDY ("Remove" via list::erase(std::remove); and what it actually does to list and past-list objects)
// Copy or uncomment the function below in place of Scene::RemoveGameObject. Rest of the code in this commit
// naturally leads to the interesting behaviors commented inside below, afterwards it is fixed and you should not see this.
/**
void Scene::RemoveGameObject(GameObject& object) {
    printf_s("\nOBJECT TO BE ERASED: %p\n", &object);
    int objCount = 0;
    printf_s("== POINTERS AT FUNCTION START ==\n");
    // XXX: "foreach" equivalent is "for (GameObject* &iter : objsInScene)", which I would have never decoded without prior knowledge about iterators
    for (auto iter = objsInScene.begin(); iter != objsInScene.end(); iter++) {
        objCount++;
        printf_s("GameObject %i: %p\n", objCount, *iter);
    }

    // Go to char create scene, trigger error text by trying to "Fight" with 0 Strength and/or 0 Wits.
    // Then "fix" your stats and press "Fight" again.
    // There should have been two (main.cpp -> errorText) objects with identical pointers that std::remove wiped IN-PLACE in objsInScene.
    auto stdRemoveIter = std::remove(objsInScene.begin(), objsInScene.end(), &object);
    // With these two objects wiped, and std::remove "copying" the subsequent elements in order,
    // new range end will LOOK LIKE it's the 2nd-last list object / the object two places after the 1st-deleted.
    // This interesting relative positioning is accidental - this next value is NOT actually part of the list, it's the effect after std::remove!
    printf_s("RANGE END AFTER std::remove: %p\n", *stdRemoveIter);
    // We're trying to erase that value above from the list, but it is NOT part of the list. UNDEFINED BEHAVIOR. (In VS2019: no-op?)
    auto postEraseIter = this->objsInScene.erase(stdRemoveIter);
    // We can go "backwards" on the erase iterator, unlike on std::remove iterator.
    // These reads should be invalid (see above), but here and now it seems we're reading old element 19 (new past-the-end;
    // maybe sensible return if nothing in the list was deleted) and old element 18 (new last element).
    printf_s("LAST ERASED OBJECT: %p\n", *(--postEraseIter));
    printf_s("OBJECT AFTER LAST ERASED OBJECT: %p\n", *postEraseIter);

    objCount = 0;
    printf_s("== POINTERS AFTER ERASE OPERATION ==\n");
    // Should print 20-2=18 elements, prints 19. IDK.
    for (auto iter = objsInScene.begin(); iter != objsInScene.end(); iter++) {
        objCount++;
        printf_s("GameObject %i: %p\n", objCount, *iter);
    }

    // Bogus std::remove that won't remove anything, for refreshing. Returns well-defined
    // "iterator to the element that follows the last element not removed", aka list past-the-end.
    auto stdRemoveIter2 = std::remove(objsInScene.begin(), objsInScene.end(), &object);
    // Next print claim is bogus. It's accidentally correct only because we're reading old element 20, which was copied into element 19
    // (which itself should not be part of the list anymore, but seems to be treated as one.)
    printf_s("THIS SHOULD BE END OF erase'D LIST: %p\n", *stdRemoveIter2);

    // If you liked this experiment, go read up THOROUGHLY on the std::remove algorithm behavior, which this code confirms:
    // https://cplusplus.com/reference/algorithm/remove/
}
/**/
