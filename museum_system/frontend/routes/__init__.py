# -*- coding: utf-8 -*-
"""
Ініціалізація модуля маршрутів
"""

from routes.exhibits import exhibits_bp
from routes.halls import halls_bp
from routes.visitors import visitors_bp
from routes.tours import tours_bp

__all__ = ['exhibits_bp', 'halls_bp', 'visitors_bp', 'tours_bp']
