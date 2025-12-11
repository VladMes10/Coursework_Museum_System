# -*- coding: utf-8 -*-
"""
Маршрути для роботи з екскурсіями
"""

from flask import Blueprint, render_template, request, redirect, url_for, flash
from api_client import tour_api, hall_api, visitor_api
from utils import enrich_tour, enrich_hall, enrich_visitor
from config import TOUR_STATUSES

tours_bp = Blueprint('tours', __name__, url_prefix='/tours')


@tours_bp.route('/')
def list_tours():
    """Список всіх екскурсій"""
    tours = [enrich_tour(t) for t in tour_api.get_all()]
    
    # Сортування за датою
    tours = sorted(tours, key=lambda x: x.get('dateTime', ''), reverse=True)
    
    # Підрахунок кількості
    total_count = len(tours)
    
    return render_template('tours/list.html', tours=tours, total_count=total_count)


@tours_bp.route('/<int:tour_id>')
def tour_detail(tour_id):
    """Детальна інформація про екскурсію"""
    tour = tour_api.get_by_id(tour_id)
    if not tour:
        flash('Екскурсію не знайдено', 'error')
        return redirect(url_for('tours.list_tours'))
    
    tour = enrich_tour(tour)
    
    halls = []
    for hall_id in tour.get('hallIds', []):
        hall = hall_api.get_by_id(hall_id)
        if hall:
            halls.append(enrich_hall(hall))
    
    visitors = []
    for visitor_id in tour.get('visitorIds', []):
        visitor = visitor_api.get_by_id(visitor_id)
        if visitor:
            visitors.append(enrich_visitor(visitor))
    
    all_visitors = [enrich_visitor(v) for v in visitor_api.get_all()]
    available_visitors = [v for v in all_visitors if v['id'] not in tour.get('visitorIds', [])]
    
    return render_template(
        'tours/detail.html',
        tour=tour,
        halls=halls,
        visitors=visitors,
        available_visitors=available_visitors
    )


@tours_bp.route('/create', methods=['GET', 'POST'])
def create_tour():
    """Організація нової екскурсії"""
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    
    if request.method == 'POST':
        hall_ids = request.form.getlist('hallIds')
        
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'guide': request.form.get('guide'),
            'dateTime': request.form.get('dateTime'),
            'duration': int(request.form.get('duration', 60)),
            'price': float(request.form.get('price', 0)),
            'maxParticipants': int(request.form.get('maxParticipants', 20)),
            'hallIds': [int(h) for h in hall_ids] if hall_ids else []
        }
        
        result = tour_api.create(data)
        if result:
            flash('Екскурсію успішно організовано!', 'success')
            return redirect(url_for('tours.list_tours'))
        else:
            flash('Помилка організації екскурсії', 'error')
    
    return render_template(
        'tours/form.html',
        action='create',
        tour=None,
        halls=halls,
        tour_statuses=TOUR_STATUSES
    )


@tours_bp.route('/<int:tour_id>/edit', methods=['GET', 'POST'])
def edit_tour(tour_id):
    """Редагування екскурсії"""
    tour = tour_api.get_by_id(tour_id)
    if not tour:
        flash('Екскурсію не знайдено', 'error')
        return redirect(url_for('tours.list_tours'))
    
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    
    if request.method == 'POST':
        hall_ids = request.form.getlist('hallIds')
        
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'guide': request.form.get('guide'),
            'dateTime': request.form.get('dateTime'),
            'duration': int(request.form.get('duration', 60)),
            'price': float(request.form.get('price', 0)),
            'maxParticipants': int(request.form.get('maxParticipants', 20)),
            'status': int(request.form.get('status', 0)),
            'hallIds': [int(h) for h in hall_ids] if hall_ids else []
        }
        
        result = tour_api.update(tour_id, data)
        if result:
            flash('Екскурсію оновлено!', 'success')
            return redirect(url_for('tours.tour_detail', tour_id=tour_id))
        else:
            flash('Помилка оновлення екскурсії', 'error')
    
    return render_template(
        'tours/form.html',
        action='edit',
        tour=tour,
        halls=halls,
        tour_statuses=TOUR_STATUSES
    )


@tours_bp.route('/<int:tour_id>/delete', methods=['POST'])
def delete_tour(tour_id):
    """Скасування екскурсії"""
    if tour_api.delete(tour_id):
        flash('Екскурсію скасовано!', 'success')
    else:
        flash('Помилка скасування', 'error')
    return redirect(url_for('tours.list_tours'))


@tours_bp.route('/<int:tour_id>/add_visitor/<int:visitor_id>', methods=['POST'])
def add_visitor_to_tour(tour_id, visitor_id):
    """Додати відвідувача до екскурсії"""
    if tour_api.add_visitor(tour_id, visitor_id):
        flash('Відвідувача додано до екскурсії!', 'success')
    else:
        flash('Помилка додавання відвідувача', 'error')
    return redirect(url_for('tours.tour_detail', tour_id=tour_id))


@tours_bp.route('/<int:tour_id>/remove_visitor/<int:visitor_id>', methods=['POST'])
def remove_visitor_from_tour(tour_id, visitor_id):
    """Видалити відвідувача з екскурсії"""
    if tour_api.remove_visitor(tour_id, visitor_id):
        flash('Відвідувача видалено з екскурсії!', 'success')
    else:
        flash('Помилка видалення відвідувача', 'error')
    return redirect(url_for('tours.tour_detail', tour_id=tour_id))


@tours_bp.route('/<int:tour_id>/book', methods=['POST'])
def book_tour(tour_id):
    """Записатися на екскурсію"""
    from flask import session
    
    if 'user_id' not in session:
        flash('Необхідно увійти для бронювання', 'error')
        return redirect(url_for('login'))
    
    visitor_id = session.get('user_id')
    
    if tour_api.add_visitor(tour_id, visitor_id):
        flash('Ви успішно записалися на екскурсію!', 'success')
    else:
        flash('Помилка бронювання: Помилка з\'єднання з сервером', 'error')
    
    return redirect(url_for('tours.tour_detail', tour_id=tour_id))


@tours_bp.route('/<int:tour_id>/cancel', methods=['POST'])
def cancel_tour(tour_id):
    """Скасувати бронювання екскурсії"""
    from flask import session
    
    if 'user_id' not in session:
        flash('Необхідно увійти для скасування бронювання', 'error')
        return redirect(url_for('login'))
    
    visitor_id = session.get('user_id')
    
    if tour_api.remove_visitor(tour_id, visitor_id):
        flash('Бронювання скасовано!', 'success')
    else:
        flash('Помилка скасування бронювання', 'error')
    
    return redirect(url_for('tours.tour_detail', tour_id=tour_id))
