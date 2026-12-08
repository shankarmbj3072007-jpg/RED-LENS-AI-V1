-- RED LENS AI — Supabase PostgreSQL Schema & Row Level Security (RLS)

create extension if not exists "pgcrypto";

-- 1. Patients Table
create table if not exists public.patients (
  id uuid primary key default gen_random_uuid(),
  patient_id text unique not null,
  full_name text not null,
  age integer not null check (age > 0 and age <= 120),
  gender text not null check (gender in ('Female', 'Male', 'Other')),
  mobile_number text not null,
  address text not null,
  created_by uuid references auth.users(id) on delete set null,
  created_at timestamptz not null default now()
);

-- 2. Screening Sessions Table
create table if not exists public.screenings (
  id uuid primary key default gen_random_uuid(),
  patient_id text not null references public.patients(patient_id) on delete cascade,
  symptoms text[] not null default '{}',
  nail_bed_values numeric[] not null,
  nail_bed_avg numeric not null,
  nail_bed_status text not null,
  eye_conjunctiva_values numeric[] not null,
  eye_conjunctiva_avg numeric not null,
  eye_conjunctiva_status text not null,
  hb_reading_1 numeric not null,
  hb_reading_2 numeric not null,
  hb_reading_3 numeric not null,
  hb_average numeric not null,
  screening_summary text not null,
  is_prototype_demo boolean not null default false,
  scanned_at timestamptz not null default now(),
  recorded_by uuid references auth.users(id) on delete set null
);

-- 3. Enable Row Level Security (RLS)
alter table public.patients enable row level security;
alter table public.screenings enable row level security;

-- Authenticated clinicians/operators can read and insert records
create policy "Authenticated users can read patients"
  on public.patients for select
  to authenticated
  using (true);

create policy "Authenticated users can insert patients"
  on public.patients for insert
  to authenticated
  with check (auth.uid() = created_by);

create policy "Authenticated users can read screenings"
  on public.screenings for select
  to authenticated
  using (true);

create policy "Authenticated users can insert screenings"
  on public.screenings for insert
  to authenticated
  with check (auth.uid() = recorded_by);
