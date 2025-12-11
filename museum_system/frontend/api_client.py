# -*- coding: utf-8 -*-
"""
API клієнти для взаємодії з C++ бекендом
"""

import requests
from requests.adapters import HTTPAdapter
from urllib3.util.retry import Retry
from typing import List, Dict, Optional, Any
from config import API_BASE_URL, REQUEST_TIMEOUT
from functools import lru_cache
import time

# Глобальна сесія для перевикористання TCP з'єднань
_session = None

def get_session() -> requests.Session:
    """Отримати або створити HTTP сесію з оптимізаціями"""
    global _session
    if _session is None:
        _session = requests.Session()
        # Налаштування для швидких повторних запитів
        adapter = HTTPAdapter(
            pool_connections=10,
            pool_maxsize=20,
            max_retries=Retry(total=1, backoff_factor=0.1)
        )
        _session.mount('http://', adapter)
        _session.mount('https://', adapter)
    return _session


class BaseAPIClient:
    """Базовий клас API клієнта"""
    
    def __init__(self, endpoint: str):
        self.base_url = f"{API_BASE_URL}/{endpoint}"
        self._cache = {}
        self._cache_time = {}
        self._cache_ttl = 300  # 5 хвилин кеш для стабільної роботи
    
    def _request(self, method: str, url: str, **kwargs) -> Optional[Any]:
        """Виконання HTTP запиту через сесію"""
        try:
            kwargs.setdefault('timeout', REQUEST_TIMEOUT)
            session = get_session()
            response = session.request(method, url, **kwargs)
            
            # Намагаємося отримати JSON навіть при помилці
            try:
                data = response.json() if response.content else None
            except:
                data = None
            
            # Якщо помилка, повертаємо відповідь з error полем
            if response.status_code >= 400:
                if data and 'error' in data:
                    return data
                return {'error': f'HTTP {response.status_code}', 'success': False}
            
            return data
        except requests.exceptions.RequestException as e:
            print(f"API помилка [{method} {url}]: {e}")
            return None
    
    def _get_cached(self, key: str, ttl: Optional[int] = None) -> Optional[Any]:
        """Отримати дані з кешу"""
        cache_ttl = ttl or self._cache_ttl
        if key in self._cache:
            if time.time() - self._cache_time.get(key, 0) < cache_ttl:
                return self._cache[key]
            else:
                del self._cache[key]
                del self._cache_time[key]
        return None
    
    def _set_cache(self, key: str, value: Any) -> None:
        """Зберегти дані в кеш"""
        self._cache[key] = value
        self._cache_time[key] = time.time()
    
    def get_all(self) -> List[Dict]:
        """Отримати всі записи"""
        cache_key = f"{self.base_url}:all"
        cached = self._get_cached(cache_key)
        if cached is not None:
            return cached
        
        result = self._request('GET', self.base_url)
        data = result if isinstance(result, list) else []
        self._set_cache(cache_key, data)
        return data
    
    def get_by_id(self, item_id: int) -> Optional[Dict]:
        """Отримати запис за ID"""
        result = self._request('GET', f"{self.base_url}/get", params={'id': item_id})
        return result
    
    def create(self, data: Dict) -> Optional[Dict]:
        """Створити новий запис"""
        # Інвалідуємо кеш при створенні
        cache_key = f"{self.base_url}:all"
        if cache_key in self._cache:
            del self._cache[cache_key]
        return self._request('POST', self.base_url, json=data)
    
    def update(self, item_id: int, data: Dict) -> Optional[Dict]:
        """Оновити запис"""
        data['id'] = item_id
        # Інвалідуємо кеш при оновленні
        cache_key = f"{self.base_url}:all"
        if cache_key in self._cache:
            del self._cache[cache_key]
        return self._request('PUT', self.base_url, json=data)
    
    def delete(self, item_id: int) -> bool:
        """Видалити запис"""
        # Інвалідуємо кеш при видаленні
        cache_key = f"{self.base_url}:all"
        if cache_key in self._cache:
            del self._cache[cache_key]
        result = self._request('DELETE', self.base_url, params={'id': item_id})
        return result is not None and result.get('success', False)


class ExhibitAPI(BaseAPIClient):
    """API для експонатів"""
    
    def __init__(self):
        super().__init__("exhibits")
    
    def get_by_hall(self, hall_id: int) -> List[Dict]:
        result = self._request('GET', self.base_url, params={'hallId': hall_id})
        return result if isinstance(result, list) else []
    
    def get_by_category(self, category: str) -> List[Dict]:
        result = self._request('GET', self.base_url, params={'category': category})
        return result if isinstance(result, list) else []


class HallAPI(BaseAPIClient):
    def __init__(self):
        super().__init__("halls")


class VisitorAPI(BaseAPIClient):
    def __init__(self):
        super().__init__("visitors")


class TourAPI(BaseAPIClient):
    def __init__(self):
        super().__init__("tours")
    
    def get_active(self) -> List[Dict]:
        result = self._request('GET', self.base_url, params={'active': 'true'})
        return result if isinstance(result, list) else []
    
    def register_visitor(self, tour_id: int, visitor_id: int) -> Optional[Dict]:
        result = self._request('POST', f"{self.base_url}/register", 
                               json={'tourId': int(tour_id), 'visitorId': int(visitor_id)})
        return result
    
    def unregister_visitor(self, tour_id: int, visitor_id: int) -> Optional[Dict]:
        result = self._request('POST', f"{self.base_url}/unregister",
                               json={'tourId': int(tour_id), 'visitorId': int(visitor_id)})
        return result


class MuseumAPI:
    @staticmethod
    def get_info() -> Dict:
        try:
            session = get_session()
            response = session.get(f"{API_BASE_URL}/museum", timeout=REQUEST_TIMEOUT)
            if response.status_code == 200:
                return response.json()
        except:
            pass
        return {}
    
    @staticmethod
    def get_statistics() -> Dict:
        try:
            session = get_session()
            response = session.get(f"{API_BASE_URL}/statistics", timeout=REQUEST_TIMEOUT)
            if response.status_code == 200:
                return response.json()
        except:
            pass
        return {'exhibitCount': 0, 'hallCount': 0, 'visitorCount': 0, 'tourCount': 0}


# Глобальні екземпляри
exhibit_api = ExhibitAPI()
hall_api = HallAPI()
visitor_api = VisitorAPI()
tour_api = TourAPI()
museum_api = MuseumAPI()
