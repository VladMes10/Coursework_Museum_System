# -*- coding: utf-8 -*-
"""
Головний файл Flask додатку з авторизацією
"""

from flask import Flask, render_template, redirect, url_for, request, session, flash
from functools import wraps
from config import API_BASE_URL, FRONTEND_PORT, ADMIN_USERNAME, ADMIN_PASSWORD, TICKET_PRICES, SECRET_KEY, FLASK_HOST
from api_client import VisitorAPI, TourAPI, ExhibitAPI, HallAPI
from datetime import datetime
import hashlib
import requests
from concurrent.futures import ThreadPoolExecutor, as_completed
from werkzeug.security import generate_password_hash, check_password_hash

app = Flask(__name__)
app.secret_key = SECRET_KEY

# API клієнти
visitor_api = VisitorAPI()
tour_api = TourAPI()
exhibit_api = ExhibitAPI()
hall_api = HallAPI()

# Thread pool для паралельних запитів
executor = ThreadPoolExecutor(max_workers=4)


# ============== ДЕКОРАТОРИ АВТОРИЗАЦІЇ ==============

def login_required(f):
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if 'user' not in session:
            flash('Будь ласка, увійдіть в систему', 'warning')
            return redirect(url_for('login', next=request.url))
        return f(*args, **kwargs)
    return decorated_function


def admin_required(f):
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if 'user' not in session:
            flash('Будь ласка, увійдіть в систему', 'warning')
            return redirect(url_for('login', next=request.url))
        if not session.get('is_admin'):
            flash('Доступ заборонено. Потрібні права адміністратора.', 'danger')
            return redirect(url_for('index'))
        return f(*args, **kwargs)
    return decorated_function


def visitor_required(f):
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if 'user' not in session:
            flash('Будь ласка, увійдіть в систему', 'warning')
            return redirect(url_for('login', next=request.url))
        if session.get('is_admin'):
            flash('Ця функція доступна тільки для відвідувачів', 'warning')
            return redirect(url_for('index'))
        return f(*args, **kwargs)
    return decorated_function


# ============== КОНТЕКСТНИЙ ПРОЦЕСОР ==============

@app.context_processor
def inject_user():
    return {
        'current_user': session.get('user'),
        'is_admin': session.get('is_admin', False),
        'is_logged_in': 'user' in session,
        'ticket_prices': TICKET_PRICES
    }


# ============== АВТОРИЗАЦІЯ ==============

@app.route('/login', methods=['GET', 'POST'])
def login():
    if 'user' in session:
        return redirect(url_for('index'))
        
    if request.method == 'POST':
        username = request.form.get('username', '').strip()
        password = request.form.get('password', '')
        login_type = request.form.get('login_type', 'visitor')
        
        if not username or not password:
            flash('Введіть логін та пароль', 'danger')
            return render_template('auth/login.html')
        
        if login_type == 'admin':
            if username == ADMIN_USERNAME and password == ADMIN_PASSWORD:
                session['user'] = {'username': username, 'name': 'Адміністратор'}
                session['is_admin'] = True
                flash('Ласкаво просимо, адміністраторе!', 'success')
                next_page = request.args.get('next')
                return redirect(next_page if next_page else url_for('admin_dashboard'))
            else:
                flash('Невірний логін або пароль адміністратора', 'danger')
        else:
            visitors = visitor_api.get_all()
            found_visitor = None
            for v in visitors:
                if v.get('email', '').lower() == username.lower():
                    found_visitor = v
                    break
                if v.get('name', '').lower() == username.lower():
                    found_visitor = v
                    break
            
            if found_visitor:
                # Перевіряємо пароль
                password_hash = found_visitor.get('password_hash') or found_visitor.get('passwordHash')
                
                # Якщо немає хешу (стара реєстрація без пароля), дозволяємо вхід
                if not password_hash or check_password_hash(password_hash, password):
                    session['user'] = {
                        'id': int(found_visitor.get('id', 0)),  # Гарантуємо що ID це int
                        'name': found_visitor.get('name'),
                        'email': found_visitor.get('email'),
                        'type': found_visitor.get('type', 'REGULAR'),
                        'phone': found_visitor.get('phone', '')
                    }
                    session['is_admin'] = False
                    flash(f'Ласкаво просимо, {found_visitor.get("name")}!', 'success')
                    next_page = request.args.get('next')
                    return redirect(next_page if next_page else url_for('visitor_profile'))
                else:
                    flash('Невірний пароль', 'danger')
            else:
                flash('Користувача не знайдено. Перевірте email або зареєструйтесь.', 'danger')
    
    return render_template('auth/login.html')


@app.route('/register', methods=['GET', 'POST'])
def register():
    if 'user' in session:
        return redirect(url_for('index'))
    
    if request.method == 'POST':
        name = request.form.get('name', '').strip()
        email = request.form.get('email', '').strip()
        phone = request.form.get('phone', '').strip()
        password = request.form.get('password', '')
        password_confirm = request.form.get('password_confirm', '')
        visitor_type = request.form.get('type', 'REGULAR')
        
        if not name or not email:
            flash('Введіть ім\'я та email', 'danger')
            return render_template('auth/register.html')
        
        if not password or len(password) < 6:
            flash('Пароль має бути мінімум 6 символів', 'danger')
            return render_template('auth/register.html')
        
        if password != password_confirm:
            flash('Паролі не збігаються', 'danger')
            return render_template('auth/register.html')
        
        visitors = visitor_api.get_all()
        for v in visitors:
            if v.get('email', '').lower() == email.lower():
                flash('Користувач з таким email вже існує', 'danger')
                return render_template('auth/register.html')
        
        # Генеруємо хеш пароля
        password_hash = generate_password_hash(password)
        
        result = visitor_api.create({
            'name': name,
            'email': email,
            'phone': phone,
            'type': visitor_type,
            'password_hash': password_hash  # Передаємо хеш на бекенд
        })
        
        if result and result.get('id'):
            session['user'] = {
                'id': int(result.get('id', 0)),  # Гарантуємо що ID це int
                'name': name,
                'email': email,
                'type': visitor_type,
                'phone': phone
            }
            session['is_admin'] = False
            flash('Реєстрація успішна! Ласкаво просимо!', 'success')
            return redirect(url_for('visitor_profile'))
        else:
            flash('Помилка реєстрації. Спробуйте пізніше.', 'danger')
    
    return render_template('auth/register.html')


@app.route('/logout')
def logout():
    session.clear()
    flash('Ви вийшли з системи', 'info')
    return redirect(url_for('index'))


# ============== ПРОФІЛЬ ВІДВІДУВАЧА ==============

@app.route('/profile')
@visitor_required
def visitor_profile():
    user_id = session['user'].get('id')
    
    # Конвертуємо user_id в int для порівняння
    try:
        user_id_int = int(user_id) if user_id else None
    except (ValueError, TypeError):
        user_id_int = None
    
    visitor_data = visitor_api.get_by_id(user_id) if user_id else session['user']
    
    # Отримуємо всі туры без кеша - поточний запит
    try:
        response = requests.get(f"{API_BASE_URL}/tours", timeout=10)
        all_tours = response.json() if response.status_code == 200 else []
    except:
        all_tours = []
    
    my_tours = []
    
    if all_tours and user_id_int:
        for tour in all_tours:
            visitor_ids = tour.get('visitorIds', [])
            # Конвертуємо всі ID в int для порівняння
            visitor_ids_int = []
            for vid in visitor_ids:
                try:
                    visitor_ids_int.append(int(vid))
                except (ValueError, TypeError):
                    visitor_ids_int.append(vid)
            
            if user_id_int in visitor_ids_int:
                my_tours.append(tour)
    
    # Сортуємо екскурсії за датою
    my_tours = sorted(my_tours, key=lambda x: x.get('dateTime', ''), reverse=True)
    
    ticket_price = TICKET_PRICES.get(session['user'].get('type', 'regular'), TICKET_PRICES['regular'])
    
    return render_template('visitor/profile.html', 
                         visitor=visitor_data, 
                         my_tours=my_tours,
                         ticket_price=ticket_price)


@app.route('/profile/edit', methods=['GET', 'POST'])
@visitor_required
def edit_profile():
    user_id = session['user'].get('id')
    
    if request.method == 'POST':
        name = request.form.get('name', '').strip()
        phone = request.form.get('phone', '').strip()
        
        if not name:
            flash('Введіть ім\'я', 'danger')
            return render_template('visitor/edit_profile.html')
        
        result = visitor_api.update(user_id, {
            'id': user_id,
            'name': name,
            'email': session['user']['email'],
            'phone': phone,
            'type': session['user']['type']
        })
        
        if result:
            session['user']['name'] = name
            session['user']['phone'] = phone
            flash('Профіль оновлено', 'success')
            return redirect(url_for('visitor_profile'))
        else:
            flash('Помилка оновлення профілю', 'danger')
    
    visitor_data = visitor_api.get_by_id(user_id) if user_id else session['user']
    return render_template('visitor/edit_profile.html', visitor=visitor_data)


# ============== БРОНЮВАННЯ ЕКСКУРСІЙ ==============

@app.route('/tours/book/<int:tour_id>', methods=['POST'])
@visitor_required
def book_tour(tour_id):
    user_id = session['user'].get('id')
    
    # Конвертуємо в int якщо потрібно
    if user_id is not None:
        try:
            user_id = int(user_id)
        except (ValueError, TypeError):
            user_id = None
    
    if not user_id:
        flash('Помилка: не вдалося визначити вашого профілю. Спробуйте перезайти.', 'danger')
        return redirect(url_for('tours_list'))
    
    result = tour_api.register_visitor(tour_id, user_id)
    
    if result and result.get('success'):
        flash('Ви успішно зареєстровані на екскурсію!', 'success')
    else:
        error_msg = result.get('error', 'Невідома помилка') if result else 'Помилка з\'єднання з сервером'
        flash(f'Помилка бронювання: {error_msg}', 'danger')
    
    return redirect(url_for('tours_detail', id=tour_id))


@app.route('/tours/cancel/<int:tour_id>', methods=['POST'])
@visitor_required
def cancel_tour(tour_id):
    user_id = session['user'].get('id')
    
    result = tour_api.unregister_visitor(tour_id, user_id)
    
    if result and result.get('success'):
        flash('Бронювання скасовано', 'info')
    else:
        error_msg = result.get('error', 'Невідома помилка') if result else 'Помилка з\'єднання з сервером'
        flash(f'Помилка скасування: {error_msg}', 'danger')
    
    return redirect(url_for('tours_detail', id=tour_id))


# ============== ПОКУПКА КВИТКІВ ==============

@app.route('/tickets')
@visitor_required
def tickets_page():
    return render_template('visitor/tickets.html', 
                         ticket_prices=TICKET_PRICES,
                         user_type=session['user'].get('type', 'regular'))


@app.route('/tickets/buy', methods=['POST'])
@visitor_required
def buy_ticket():
    ticket_type = request.form.get('ticket_type', session['user'].get('type', 'regular'))
    quantity = int(request.form.get('quantity', 1))
    
    price = TICKET_PRICES.get(ticket_type, TICKET_PRICES['regular'])
    total = price * quantity
    
    if 'tickets' not in session:
        session['tickets'] = []
    
    session['tickets'].append({
        'type': ticket_type,
        'quantity': quantity,
        'price': price,
        'total': total,
        'date': datetime.now().strftime('%d.%m.%Y %H:%M'),
        'id': len(session.get('tickets', [])) + 1
    })
    session.modified = True
    
    flash(f'Квиток(и) придбано! Загальна сума: {total} грн', 'success')
    return redirect(url_for('my_tickets'))


@app.route('/my-tickets')
@visitor_required
def my_tickets():
    tickets = session.get('tickets', [])
    total_spent = sum(t.get('total', 0) for t in tickets)
    return render_template('visitor/my_tickets.html', 
                         tickets=tickets,
                         total_spent=total_spent)


# ============== АДМІН ПАНЕЛЬ ==============

@app.route('/admin')
@admin_required
def admin_dashboard():
    # Виконуємо запити паралельно
    def get_exhibits():
        try:
            return exhibit_api.get_all()
        except:
            return []
    
    def get_halls():
        try:
            return hall_api.get_all()
        except:
            return []
    
    def get_visitors():
        try:
            return visitor_api.get_all()
        except:
            return []
    
    def get_tours():
        try:
            return tour_api.get_all()
        except:
            return []
    
    # Запускаємо запити в паралельному режимі
    futures = {
        'exhibits': executor.submit(get_exhibits),
        'halls': executor.submit(get_halls),
        'visitors': executor.submit(get_visitors),
        'tours': executor.submit(get_tours)
    }
    
    # Збираємо результати
    exhibits = []
    halls = []
    visitors = []
    tours = []
    
    try:
        exhibits = futures['exhibits'].result(timeout=15)
    except:
        pass
    
    try:
        halls = futures['halls'].result(timeout=15)
    except:
        pass
    
    try:
        visitors = futures['visitors'].result(timeout=15)
    except:
        pass
    
    try:
        tours = futures['tours'].result(timeout=15)
    except:
        pass
    
    total_value = sum(e.get('value', 0) for e in exhibits) if exhibits else 0
    
    active_tours = len([t for t in tours if t.get('status') == 'SCHEDULED']) if tours else 0
    total_participants = sum(len(t.get('visitorIds', [])) for t in tours) if tours else 0
    
    visitor_types = {}
    for v in visitors:
        vtype = v.get('type', 'REGULAR')
        visitor_types[vtype] = visitor_types.get(vtype, 0) + 1
    
    stats = {
        'exhibits_count': len(exhibits) if exhibits else 0,
        'halls_count': len(halls) if halls else 0,
        'visitors_count': len(visitors) if visitors else 0,
        'tours_count': len(tours) if tours else 0,
        'total_value': total_value,
        'active_tours': active_tours,
        'total_participants': total_participants,
        'visitor_types': visitor_types
    }
    
    recent_visitors = sorted(visitors, key=lambda x: x.get('id', 0), reverse=True)[:5] if visitors else []
    upcoming_tours = [t for t in tours if t.get('status') == 'SCHEDULED'][:5] if tours else []
    
    return render_template('admin/dashboard.html', 
                         stats=stats,
                         recent_visitors=recent_visitors,
                         upcoming_tours=upcoming_tours)


@app.route('/admin/exhibits')
@admin_required
def admin_exhibits():
    exhibits = exhibit_api.get_all()
    halls = hall_api.get_all()
    return render_template('admin/exhibits.html', exhibits=exhibits, halls=halls)


@app.route('/admin/exhibits/create', methods=['GET', 'POST'])
@admin_required
def admin_create_exhibit():
    halls = hall_api.get_all()
    
    if request.method == 'POST':
        data = {
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'author': request.form.get('author', '').strip(),
            'category': request.form.get('category', 'ARTIFACT'),
            'creationYear': int(request.form.get('year', 0)) if request.form.get('year') else 0,
            'value': float(request.form.get('value', 0)) if request.form.get('value') else 0,
            'hallId': int(request.form.get('hallId', 0)) if request.form.get('hallId') else 0
        }
        
        result = exhibit_api.create(data)
        if result and result.get('id'):
            flash('Експонат створено!', 'success')
            return redirect(url_for('admin_exhibits'))
        else:
            flash('Помилка створення експоната', 'danger')
    
    return render_template('admin/exhibit_form.html', exhibit=None, halls=halls)


@app.route('/admin/exhibits/edit/<int:id>', methods=['GET', 'POST'])
@admin_required
def admin_edit_exhibit(id):
    exhibit = exhibit_api.get_by_id(id)
    halls = hall_api.get_all()
    
    if not exhibit:
        flash('Експонат не знайдено', 'danger')
        return redirect(url_for('admin_exhibits'))
    
    if request.method == 'POST':
        data = {
            'id': id,
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'author': request.form.get('author', '').strip(),
            'category': request.form.get('category', 'ARTIFACT'),
            'creationYear': int(request.form.get('year', 0)) if request.form.get('year') else 0,
            'value': float(request.form.get('value', 0)) if request.form.get('value') else 0,
            'hallId': int(request.form.get('hallId', 0)) if request.form.get('hallId') else 0
        }
        
        result = exhibit_api.update(id, data)
        if result:
            flash('Експонат оновлено!', 'success')
            return redirect(url_for('admin_exhibits'))
        else:
            flash('Помилка оновлення експоната', 'danger')
    
    return render_template('admin/exhibit_form.html', exhibit=exhibit, halls=halls)


@app.route('/admin/exhibits/delete/<int:id>', methods=['POST'])
@admin_required
def admin_delete_exhibit(id):
    result = exhibit_api.delete(id)
    if result:
        flash('Експонат видалено!', 'success')
    else:
        flash('Помилка видалення експоната', 'danger')
    return redirect(url_for('admin_exhibits'))


@app.route('/admin/tours')
@admin_required
def admin_tours():
    tours = tour_api.get_all()
    return render_template('admin/tours.html', tours=tours)


@app.route('/admin/tours/create', methods=['GET', 'POST'])
@admin_required
def admin_create_tour():
    if request.method == 'POST':
        data = {
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'guide': request.form.get('guide', '').strip(),
            'duration': int(request.form.get('duration', 60)) if request.form.get('duration') else 60,
            'maxParticipants': int(request.form.get('maxParticipants', 20)) if request.form.get('maxParticipants') else 20,
            'price': float(request.form.get('price', 0)) if request.form.get('price') else 0,
            'dateTime': request.form.get('dateTime', ''),
            'status': request.form.get('status', 'scheduled')
        }
        
        result = tour_api.create(data)
        if result and result.get('id'):
            flash('Екскурсію створено!', 'success')
            return redirect(url_for('admin_tours'))
        else:
            flash('Помилка створення екскурсії', 'danger')
    
    return render_template('admin/tour_form.html', tour=None)


@app.route('/admin/tours/edit/<int:id>', methods=['GET', 'POST'])
@admin_required
def admin_edit_tour(id):
    tour = tour_api.get_by_id(id)
    
    if not tour:
        flash('Екскурсію не знайдено', 'danger')
        return redirect(url_for('admin_tours'))
    
    if request.method == 'POST':
        # Конвертуємо datetime-local формат у стандартний
        date_time_str = request.form.get('dateTime', '')
        if date_time_str:
            # datetime-local формат: 2025-12-20T14:00
            date_time_str = date_time_str.replace('T', ' ')
        
        data = {
            'id': id,
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'guide': request.form.get('guide', '').strip(),
            'duration': int(request.form.get('duration', 60)) if request.form.get('duration') else 60,
            'maxParticipants': int(request.form.get('maxParticipants', 20)) if request.form.get('maxParticipants') else 20,
            'price': float(request.form.get('price', 0)) if request.form.get('price') else 0,
            'dateTime': date_time_str,
            'status': request.form.get('status', 'scheduled'),
            'visitorIds': tour.get('visitorIds', []),
            'hallIds': tour.get('hallIds', [])
        }
        
        print(f"DEBUG: Updating tour {id} with data: {data}")
        result = tour_api.update(id, data)
        print(f"DEBUG: Update result: {result}")
        
        if result:
            flash('Екскурсію оновлено!', 'success')
            return redirect(url_for('admin_tours'))
        else:
            flash('Помилка оновлення екскурсії', 'danger')
    
    return render_template('admin/tour_form.html', tour=tour)


@app.route('/admin/tours/delete/<int:id>', methods=['POST'])
@admin_required
def admin_delete_tour(id):
    result = tour_api.delete(id)
    if result:
        flash('Екскурсію видалено!', 'success')
    else:
        flash('Помилка видалення екскурсії', 'danger')
    return redirect(url_for('admin_tours'))


@app.route('/admin/visitors')
@admin_required
def admin_visitors():
    visitors = visitor_api.get_all()
    return render_template('admin/visitors.html', visitors=visitors)


@app.route('/admin/visitors/edit/<int:id>', methods=['GET', 'POST'])
@admin_required
def admin_edit_visitor(id):
    visitor = visitor_api.get_by_id(id)
    
    if not visitor:
        flash('Відвідувача не знайдено', 'danger')
        return redirect(url_for('admin_visitors'))
    
    if request.method == 'POST':
        data = {
            'id': id,
            'name': request.form.get('name', '').strip(),
            'email': request.form.get('email', '').strip(),
            'phone': request.form.get('phone', '').strip(),
            'type': request.form.get('type', 'regular')
        }
        
        result = visitor_api.update(id, data)
        if result:
            flash('Відвідувача оновлено!', 'success')
            return redirect(url_for('admin_visitors'))
        else:
            flash('Помилка оновлення відвідувача', 'danger')
    
    return render_template('admin/visitor_form.html', visitor=visitor)


@app.route('/admin/visitors/delete/<int:id>', methods=['POST'])
@admin_required
def admin_delete_visitor(id):
    result = visitor_api.delete(id)
    if result:
        flash('Відвідувача видалено!', 'success')
    else:
        flash('Помилка видалення відвідувача', 'danger')
    return redirect(url_for('admin_visitors'))


@app.route('/admin/visitors/create', methods=['GET', 'POST'])
@admin_required
def admin_create_visitor():
    if request.method == 'POST':
        data = {
            'name': request.form.get('name', '').strip(),
            'email': request.form.get('email', '').strip(),
            'phone': request.form.get('phone', '').strip(),
            'type': request.form.get('type', 'regular')
        }
        
        result = visitor_api.create(data)
        if result and result.get('id'):
            flash('Відвідувача створено!', 'success')
            return redirect(url_for('admin_visitors'))
        else:
            flash('Помилка створення відвідувача', 'danger')
    
    return render_template('admin/visitor_form.html', visitor=None)


@app.route('/admin/halls')
@admin_required
def admin_halls():
    halls = hall_api.get_all()
    return render_template('admin/halls.html', halls=halls)


@app.route('/admin/halls/create', methods=['GET', 'POST'])
@admin_required
def admin_create_hall():
    if request.method == 'POST':
        data = {
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'floor': int(request.form.get('floor', 1)) if request.form.get('floor') else 1,
            'capacity': int(request.form.get('capacity', 50)) if request.form.get('capacity') else 50
        }
        
        result = hall_api.create(data)
        if result and result.get('id'):
            flash('Зал створено!', 'success')
            return redirect(url_for('admin_halls'))
        else:
            flash('Помилка створення залу', 'danger')
    
    return render_template('admin/hall_form.html', hall=None)


@app.route('/admin/halls/edit/<int:id>', methods=['GET', 'POST'])
@admin_required
def admin_edit_hall(id):
    hall = hall_api.get_by_id(id)
    
    if not hall:
        flash('Зал не знайдено', 'danger')
        return redirect(url_for('admin_halls'))
    
    if request.method == 'POST':
        data = {
            'id': id,
            'name': request.form.get('name', '').strip(),
            'description': request.form.get('description', '').strip(),
            'floor': int(request.form.get('floor', 1)) if request.form.get('floor') else 1,
            'capacity': int(request.form.get('capacity', 50)) if request.form.get('capacity') else 50
        }
        
        result = hall_api.update(id, data)
        if result:
            flash('Зал оновлено!', 'success')
            return redirect(url_for('admin_halls'))
        else:
            flash('Помилка оновлення залу', 'danger')
    
    return render_template('admin/hall_form.html', hall=hall)


@app.route('/admin/halls/delete/<int:id>', methods=['POST'])
@admin_required
def admin_delete_hall(id):
    result = hall_api.delete(id)
    if result:
        flash('Зал видалено!', 'success')
    else:
        flash('Помилка видалення залу', 'danger')
    return redirect(url_for('admin_halls'))


# ============== ГОЛОВНІ МАРШРУТИ ==============

@app.route('/')
def index():
    # Виконуємо запити паралельно
    def get_exhibits():
        try:
            return exhibit_api.get_all()
        except:
            return []
    
    def get_tours():
        try:
            return tour_api.get_all()
        except:
            return []
    
    def get_halls():
        try:
            return hall_api.get_all()
        except:
            return []
    
    # Запускаємо запити в паралельному режимі
    futures = {
        'exhibits': executor.submit(get_exhibits),
        'tours': executor.submit(get_tours),
        'halls': executor.submit(get_halls)
    }
    
    # Збираємо результати з таймаутом
    all_exhibits = []
    all_tours = []
    all_halls = []
    
    try:
        all_exhibits = futures['exhibits'].result(timeout=15)
    except:
        pass
    
    try:
        all_tours = futures['tours'].result(timeout=15)
    except:
        pass
    
    try:
        all_halls = futures['halls'].result(timeout=15)
    except:
        pass
    
    exhibits = all_exhibits[:6] if all_exhibits else []
    tours = [t for t in all_tours if t.get('status') == 'SCHEDULED'][:3] if all_tours else []
    halls = all_halls[:4] if all_halls else []
    
    stats = {
        'exhibits': len(all_exhibits) if all_exhibits else 0,
        'halls': len(all_halls) if all_halls else 0,
        'tours': len(all_tours) if all_tours else 0,
        'visitors': 0
    }
    
    return render_template('index.html', 
                         exhibits=exhibits, 
                         tours=tours, 
                         halls=halls,
                         stats=stats)


# ============== ПУБЛІЧНІ СПИСКИ ==============

@app.route('/exhibits')
def exhibits_list():
    exhibits = exhibit_api.get_all()
    halls = hall_api.get_all()
    
    hall_id = request.args.get('hall')
    category = request.args.get('category')
    
    if hall_id:
        exhibits = [e for e in exhibits if str(e.get('hallId')) == hall_id]
    if category:
        exhibits = [e for e in exhibits if e.get('category') == category]
    
    return render_template('exhibits/list.html', exhibits=exhibits, halls=halls)


@app.route('/exhibits/<int:id>')
def exhibits_detail(id):
    exhibit = exhibit_api.get_by_id(id)
    if not exhibit:
        flash('Експонат не знайдено', 'danger')
        return redirect(url_for('exhibits_list'))
    
    hall = None
    if exhibit.get('hallId'):
        hall = hall_api.get_by_id(exhibit['hallId'])
    
    return render_template('exhibits/detail.html', exhibit=exhibit, hall=hall)


@app.route('/halls')
def halls_list():
    halls = hall_api.get_all()
    all_exhibits = exhibit_api.get_all()
    
    # Build exhibit count map once
    exhibit_counts = {}
    for e in all_exhibits:
        hall_id = e.get('hallId')
        if hall_id:
            exhibit_counts[hall_id] = exhibit_counts.get(hall_id, 0) + 1
    
    # Assign counts to halls
    for hall in halls:
        hall['exhibitCount'] = exhibit_counts.get(hall.get('id'), 0)
    
    # Sort halls by name
    halls = sorted(halls, key=lambda x: x.get('name', ''))
    
    total_exhibits = len(all_exhibits)
    total_count = len(halls)
    floors = len(set(h.get('floor', 1) for h in halls)) if halls else 0

    return render_template('halls/list.html', halls=halls, total_exhibits=total_exhibits, total_count=total_count, floors=floors)


@app.route('/halls/<int:id>')
def halls_detail(id):
    hall = hall_api.get_by_id(id)
    if not hall:
        flash('Зал не знайдено', 'danger')
        return redirect(url_for('halls_list'))
    
    exhibits = [e for e in exhibit_api.get_all() if e.get('hallId') == id]
    
    return render_template('halls/detail.html', hall=hall, exhibits=exhibits)


@app.route('/tours')
def tours_list():
    tours = tour_api.get_all()
    return render_template('tours/list.html', tours=tours)


@app.route('/tours/<int:id>')
def tours_detail(id):
    tour = tour_api.get_by_id(id)
    if not tour:
        flash('Екскурсію не знайдено', 'danger')
        return redirect(url_for('tours_list'))
    
    is_registered = False
    if 'user' in session and not session.get('is_admin'):
        user_id = session['user'].get('id')
        visitor_ids = tour.get('visitorIds', [])
        is_registered = user_id in visitor_ids
    
    return render_template('tours/detail.html', tour=tour, is_registered=is_registered)


@app.route('/visitors')
@admin_required
def visitors_list():
    visitors = visitor_api.get_all()
    return render_template('visitors/list.html', visitors=visitors)


@app.route('/visitors/<int:id>')
@admin_required
def visitors_detail(id):
    visitor = visitor_api.get_by_id(id)
    if not visitor:
        flash('Відвідувача не знайдено', 'danger')
        return redirect(url_for('visitors_list'))
    
    return render_template('visitors/detail.html', visitor=visitor)


# ============== ОБРОБКА ПОМИЛОК ==============

@app.errorhandler(404)
def page_not_found(e):
    return render_template('errors/404.html'), 404


@app.errorhandler(500)
def internal_error(e):
    return render_template('errors/500.html'), 500


# ============== ЗАПУСК ==============

if __name__ == '__main__':
    print("=" * 50)
    print("🏛️  Музейна Інформаційна Система")
    print("=" * 50)
    print(f"🌐 Frontend: http://localhost:{FRONTEND_PORT}")
    print(f"🔌 API: {API_BASE_URL}")
    print("-" * 50)
    print("👤 Адмін: admin / admin123")
    print("👥 Відвідувачі: email з бази даних")
    print("=" * 50)
    
    # Production mode з waitress
    try:
        from waitress import serve
        print("🚀 Запуск production сервера (waitress)...")
        serve(app, host=FLASK_HOST, port=FRONTEND_PORT, threads=8)
    except ImportError:
        print("⚠️  waitress не встановлено, використовується development сервер")
        from config import DEBUG_MODE
        app.run(host=FLASK_HOST, debug=DEBUG_MODE, port=FRONTEND_PORT, threaded=True)
