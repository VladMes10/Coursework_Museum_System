/* Основний JavaScript */

document.addEventListener('DOMContentLoaded', () => {
    initAnimations();
    initAlerts();
    initToursFilter();
    initExhibitsFilter();
    initHallsFilter();
    initVisitorsFilter();
});

/* Анімації появи елементів */
function initAnimations() {
    const elements = document.querySelectorAll('.animate-in');
    
    if ('IntersectionObserver' in window) {
        const observer = new IntersectionObserver((entries) => {
            entries.forEach((entry, i) => {
                if (entry.isIntersecting) {
                    setTimeout(() => {
                        entry.target.style.opacity = '1';
                        entry.target.style.transform = 'translateY(0)';
                    }, i * 100);
                    observer.unobserve(entry.target);
                }
            });
        }, { threshold: 0.1 });
        
        elements.forEach(el => {
            el.style.opacity = '0';
            el.style.transform = 'translateY(20px)';
            el.style.transition = 'opacity 0.5s ease, transform 0.5s ease';
            observer.observe(el);
        });
    }
}

/* Автоприховування сповіщень */
function initAlerts() {
    const alerts = document.querySelectorAll('.alert');
    alerts.forEach(alert => {
        setTimeout(() => {
            alert.style.opacity = '0';
            alert.style.transform = 'translateY(-10px)';
            alert.style.transition = 'all 0.3s ease';
            setTimeout(() => alert.remove(), 300);
        }, 5000);
    });
}

/* Фільтрація та сортування екскурсій */
function initToursFilter() {
    const searchInput = document.getElementById('searchTours');
    const statusFilter = document.getElementById('filterStatus');
    const sortSelect = document.getElementById('sortTours');
    const toursCount = document.getElementById('toursCount');
    const toursList = document.getElementById('toursList');
    
    if (!toursList) return;
    
    function filterAndSort() {
        const searchText = searchInput ? searchInput.value.toLowerCase() : '';
        const statusValue = statusFilter ? statusFilter.value.toLowerCase() : '';
        const sortValue = sortSelect ? sortSelect.value : 'date';
        
        const cards = Array.from(toursList.querySelectorAll('.tour-card'));
        
        // Фільтрація
        let visibleCount = 0;
        cards.forEach(card => {
            const name = card.dataset.name || '';
            const status = card.dataset.status || '';
            
            const matchesSearch = name.includes(searchText);
            const matchesStatus = !statusValue || status === statusValue;
            
            if (matchesSearch && matchesStatus) {
                card.style.display = '';
                visibleCount++;
            } else {
                card.style.display = 'none';
            }
        });
        
        // Сортування
        const visibleCards = cards.filter(c => c.style.display !== 'none');
        visibleCards.sort((a, b) => {
            switch (sortValue) {
                case 'price':
                    return parseFloat(a.dataset.price || 0) - parseFloat(b.dataset.price || 0);
                case 'duration':
                    return parseInt(a.dataset.duration || 0) - parseInt(b.dataset.duration || 0);
                case 'date':
                default:
                    return 0; // Залишаємо оригінальний порядок
            }
        });
        
        // Оновлення DOM
        visibleCards.forEach(card => toursList.appendChild(card));
        
        // Оновлення лічильника
        if (toursCount) {
            toursCount.textContent = visibleCount;
        }
    }
    
    if (searchInput) searchInput.addEventListener('input', filterAndSort);
    if (statusFilter) statusFilter.addEventListener('change', filterAndSort);
    if (sortSelect) sortSelect.addEventListener('change', filterAndSort);
}

/* Фільтрація експонатів */
function initExhibitsFilter() {
    const searchInput = document.getElementById('searchExhibits');
    const categoryFilter = document.getElementById('filterCategory');
    const hallFilter = document.getElementById('filterHall');
    const exhibitsCount = document.getElementById('exhibitsCount');
    const exhibitsList = document.getElementById('exhibitsList');
    
    if (!exhibitsList) return;
    
    function filterExhibits() {
        const searchText = searchInput ? searchInput.value.toLowerCase() : '';
        const categoryValue = categoryFilter ? categoryFilter.value.toLowerCase() : '';
        const hallValue = hallFilter ? hallFilter.value : '';
        
        const cards = Array.from(exhibitsList.querySelectorAll('.exhibit-card'));
        
        let visibleCount = 0;
        cards.forEach(card => {
            const name = card.dataset.name || '';
            const category = (card.dataset.category || '').toLowerCase();
            const hall = card.dataset.hall || '';
            
            const matchesSearch = name.includes(searchText);
            const matchesCategory = !categoryValue || category === categoryValue;
            const matchesHall = !hallValue || hall === hallValue;
            
            if (matchesSearch && matchesCategory && matchesHall) {
                card.style.display = '';
                visibleCount++;
            } else {
                card.style.display = 'none';
            }
        });
        
        if (exhibitsCount) {
            exhibitsCount.textContent = visibleCount;
        }
    }
    
    if (searchInput) searchInput.addEventListener('input', filterExhibits);
    if (categoryFilter) categoryFilter.addEventListener('change', filterExhibits);
    if (hallFilter) hallFilter.addEventListener('change', filterExhibits);
}

/* Фільтрація залів */
function initHallsFilter() {
    const searchInput = document.getElementById('searchHalls');
    const typeFilter = document.getElementById('filterType');
    const floorFilter = document.getElementById('filterFloor');
    const hallsCount = document.getElementById('hallsCount');
    const hallsList = document.getElementById('hallsList');
    
    if (!hallsList) return;
    
    function filterHalls() {
        const searchText = searchInput ? searchInput.value.toLowerCase() : '';
        const typeValue = typeFilter ? typeFilter.value.toLowerCase() : '';
        const floorValue = floorFilter ? floorFilter.value : '';
        
        const cards = Array.from(hallsList.querySelectorAll('.hall-card'));
        
        let visibleCount = 0;
        cards.forEach(card => {
            const name = card.dataset.name || '';
            const type = (card.dataset.type || '').toLowerCase();
            const floor = card.dataset.floor || '';
            
            const matchesSearch = name.includes(searchText);
            const matchesType = !typeValue || type === typeValue;
            const matchesFloor = !floorValue || floor === floorValue;
            
            if (matchesSearch && matchesType && matchesFloor) {
                card.style.display = '';
                visibleCount++;
            } else {
                card.style.display = 'none';
            }
        });
        
        if (hallsCount) {
            hallsCount.textContent = visibleCount;
        }
    }
    
    if (searchInput) searchInput.addEventListener('input', filterHalls);
    if (typeFilter) typeFilter.addEventListener('change', filterHalls);
    if (floorFilter) floorFilter.addEventListener('change', filterHalls);
}

/* Фільтрація відвідувачів */
function initVisitorsFilter() {
    const searchInput = document.getElementById('searchVisitors');
    const typeFilter = document.getElementById('filterVisitorType');
    const visitorsCount = document.getElementById('visitorsCount');
    const visitorsList = document.getElementById('visitorsList');
    
    if (!visitorsList) return;
    
    function filterVisitors() {
        const searchText = searchInput ? searchInput.value.toLowerCase() : '';
        const typeValue = typeFilter ? typeFilter.value.toLowerCase() : '';
        
        const cards = Array.from(visitorsList.querySelectorAll('.visitor-card'));
        
        let visibleCount = 0;
        cards.forEach(card => {
            const name = card.dataset.name || '';
            const type = (card.dataset.type || '').toLowerCase();
            
            const matchesSearch = name.includes(searchText);
            const matchesType = !typeValue || type === typeValue;
            
            if (matchesSearch && matchesType) {
                card.style.display = '';
                visibleCount++;
            } else {
                card.style.display = 'none';
            }
        });
        
        if (visitorsCount) {
            visitorsCount.textContent = visibleCount;
        }
    }
    
    if (searchInput) searchInput.addEventListener('input', filterVisitors);
    if (typeFilter) typeFilter.addEventListener('change', filterVisitors);
}
