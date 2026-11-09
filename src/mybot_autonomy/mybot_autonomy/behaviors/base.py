from abc import ABC, abstractmethod

class Behaviour(ABC):
    def __init__(self):
        pass

    
    @abstractmethod
    def start(self):
        pass

    @abstractmethod
    def stop(self):
        pass
    
    @abstractmethod
    def onUpdate(self):
        pass
    
    @abstractmethod
    def update(self):
        self.onUpdate()